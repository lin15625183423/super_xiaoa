/**
 * A_1_2: IMU数据读取
 * 【施工中】队员A负责
 */
#include "board_pins.h"
#include "m1_protocol.h"
#include "esp_log.h"
#include "bmi270.h"
#include "bmi2.h"
#include "driver/i2c.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_rom_sys.h"
#include <math.h>
#include <string.h>

static struct bmi2_dev bmi_dev;
static uint8_t bmi_addr = BOARD_BMI270_ADDR;

static const char *TAG = "A_1_2_IMU";

typedef struct {
    i2c_port_t port;
    uint8_t addr;
} bmi270_i2c_ctx_t;

static bmi270_i2c_ctx_t s_bmi_i2c = {
    .port = BOARD_I2C_PORT,
    .addr = BOARD_BMI270_ADDR,
};

static bool s_bmi_inited = false;
static float s_acc_range_g = BMI2_ACC_RANGE_4G_VAL;
static float s_gyr_range_dps = BMI2_GYR_RANGE_2000_VAL;

static BMI2_INTF_RETURN_TYPE bmi_i2c_read(uint8_t reg_addr, uint8_t *reg_data, uint32_t len, void *intf_ptr)
{
    if ((reg_data == NULL) || (intf_ptr == NULL)) return BMI2_E_NULL_PTR;
    if (len == 0) return BMI2_OK;
    if (len > BMI2_MAX_LEN) return BMI2_E_OUT_OF_RANGE;

    const bmi270_i2c_ctx_t *ctx = (const bmi270_i2c_ctx_t *)intf_ptr;
    const TickType_t timeout_ticks = pdMS_TO_TICKS(50);
    const esp_err_t err = i2c_master_write_read_device(ctx->port,
                                                       ctx->addr,
                                                       &reg_addr,
                                                       1,
                                                       reg_data,
                                                       len,
                                                       timeout_ticks);
    return (err == ESP_OK) ? BMI2_OK : BMI2_E_COM_FAIL;
}

static BMI2_INTF_RETURN_TYPE bmi_i2c_write(uint8_t reg_addr, const uint8_t *reg_data, uint32_t len, void *intf_ptr)
{
    if ((reg_data == NULL) || (intf_ptr == NULL)) return BMI2_E_NULL_PTR;
    if (len == 0) return BMI2_OK;
    if (len > BMI2_MAX_LEN) return BMI2_E_OUT_OF_RANGE;

    const bmi270_i2c_ctx_t *ctx = (const bmi270_i2c_ctx_t *)intf_ptr;
    uint8_t buf[BMI2_MAX_LEN + 1];
    buf[0] = reg_addr;
    memcpy(&buf[1], reg_data, len);

    const TickType_t timeout_ticks = pdMS_TO_TICKS(50);
    const esp_err_t err = i2c_master_write_to_device(ctx->port,
                                                     ctx->addr,
                                                     buf,
                                                     len + 1,
                                                     timeout_ticks);
    return (err == ESP_OK) ? BMI2_OK : BMI2_E_COM_FAIL;
}

static void bmi_delay_us(uint32_t period, void *intf_ptr)
{
    (void)intf_ptr;
    esp_rom_delay_us(period);
}

static esp_err_t imu_i2c_init(void)
{
    i2c_config_t cfg = {
        .mode = I2C_MODE_MASTER,
        .sda_io_num = BOARD_I2C_SDA,
        .scl_io_num = BOARD_I2C_SCL,
        .sda_pullup_en = GPIO_PULLUP_ENABLE,
        .scl_pullup_en = GPIO_PULLUP_ENABLE,
        .master.clk_speed = BOARD_I2C_FREQ_HZ,
    };

    const esp_err_t cfg_err = i2c_param_config(BOARD_I2C_PORT, &cfg);
    if (cfg_err != ESP_OK) return cfg_err;

    const esp_err_t drv_err = i2c_driver_install(BOARD_I2C_PORT, I2C_MODE_MASTER, 0, 0, 0);
    if (drv_err == ESP_ERR_INVALID_STATE) return ESP_OK;

    return drv_err;
}

static esp_err_t i2c_probe_addr(i2c_port_t port, uint8_t addr, TickType_t timeout_ticks)
{
    i2c_cmd_handle_t cmd = i2c_cmd_link_create();
    if (cmd == NULL) return ESP_ERR_NO_MEM;

    esp_err_t err = i2c_master_start(cmd);
    if (err == ESP_OK) err = i2c_master_write_byte(cmd, (addr << 1) | I2C_MASTER_WRITE, true);
    if (err == ESP_OK) err = i2c_master_stop(cmd);

    if (err == ESP_OK) err = i2c_master_cmd_begin(port, cmd, timeout_ticks);
    i2c_cmd_link_delete(cmd);
    return err;
}

static void i2c_scan(void)
{
    ESP_LOGI(TAG, "I2C scan start");

    for (uint8_t addr = 1; addr < 127; addr++)
    {
        if (i2c_probe_addr(BOARD_I2C_PORT, addr, pdMS_TO_TICKS(50)) == ESP_OK)
        {
            ESP_LOGI(TAG,
                     "found: 0x%02X",
                     addr);
        }
    }

    ESP_LOGI(TAG, "I2C scan done");
}

bool A_1_2_imu_init(void)
{
    if (imu_i2c_init() != ESP_OK)
    {
        ESP_LOGE(TAG, "i2c init failed");
        return false;
    }

    i2c_scan();

    s_bmi_i2c.addr = bmi_addr;

    memset(&bmi_dev, 0, sizeof(bmi_dev));
    bmi_dev.intf = BMI2_I2C_INTF;
    bmi_dev.intf_ptr = &s_bmi_i2c;
    bmi_dev.read = bmi_i2c_read;
    bmi_dev.write = bmi_i2c_write;
    bmi_dev.delay_us = bmi_delay_us;
    bmi_dev.read_write_len = BMI2_MAX_LEN;

    const int8_t init_rslt = bmi270_init(&bmi_dev);
    if (init_rslt != BMI2_OK)
    {
        ESP_LOGE(TAG, "bmi270 init failed: %d", init_rslt);
        return false;
    }

    const uint8_t sens_list[2] = { BMI2_ACCEL, BMI2_GYRO };
    const int8_t en_rslt = bmi270_sensor_enable(sens_list, 2, &bmi_dev);
    if (en_rslt != BMI2_OK)
    {
        ESP_LOGE(TAG, "bmi270 sensor enable failed: %d", en_rslt);
        return false;
    }

    struct bmi2_sens_config sens_cfg[2];
    memset(sens_cfg, 0, sizeof(sens_cfg));

    sens_cfg[0].type = BMI2_ACCEL;
    sens_cfg[0].cfg.acc.odr = BMI2_ACC_ODR_100HZ;
    sens_cfg[0].cfg.acc.bwp = BMI2_ACC_NORMAL_AVG4;
    sens_cfg[0].cfg.acc.filter_perf = BMI2_PERF_OPT_MODE;
    sens_cfg[0].cfg.acc.range = BMI2_ACC_RANGE_4G;

    sens_cfg[1].type = BMI2_GYRO;
    sens_cfg[1].cfg.gyr.odr = BMI2_GYR_ODR_100HZ;
    sens_cfg[1].cfg.gyr.bwp = BMI2_GYR_NORMAL_MODE;
    sens_cfg[1].cfg.gyr.filter_perf = BMI2_PERF_OPT_MODE;
    sens_cfg[1].cfg.gyr.noise_perf = BMI2_PERF_OPT_MODE;
    sens_cfg[1].cfg.gyr.range = BMI2_GYR_RANGE_2000;
    sens_cfg[1].cfg.gyr.ois_range = BMI2_GYR_OIS_2000;

    const int8_t cfg_rslt = bmi2_set_sensor_config(sens_cfg, 2, &bmi_dev);
    if (cfg_rslt != BMI2_OK)
    {
        ESP_LOGE(TAG, "bmi270 set cfg failed: %d", cfg_rslt);
        return false;
    }

    s_acc_range_g = BMI2_ACC_RANGE_4G_VAL;
    s_gyr_range_dps = BMI2_GYR_RANGE_2000_VAL;
    s_bmi_inited = true;

    return true;
}

bool A_1_2_imu_read(float *ax, float *ay, float *az,
                     float *gx, float *gy, float *gz,
                     float *acc_strength, float *gyro_strength)
{
    if (!s_bmi_inited)
    {
        ESP_LOGE(TAG, "imu not inited");
        return false;
    }

    struct bmi2_sens_data data;
    memset(&data, 0, sizeof(data));

    const int8_t rslt = bmi2_get_sensor_data(&data, &bmi_dev);
    if (rslt != BMI2_OK)
    {
        ESP_LOGE(TAG, "bmi270 read failed: %d", rslt);
        return false;
    }

    const float ax_v = ((float)data.acc.x * s_acc_range_g) / 32768.0f;
    const float ay_v = ((float)data.acc.y * s_acc_range_g) / 32768.0f;
    const float az_v = ((float)data.acc.z * s_acc_range_g) / 32768.0f;
    const float gx_v = ((float)data.gyr.x * s_gyr_range_dps) / 32768.0f;
    const float gy_v = ((float)data.gyr.y * s_gyr_range_dps) / 32768.0f;
    const float gz_v = ((float)data.gyr.z * s_gyr_range_dps) / 32768.0f;

    const float acc_str_v = sqrtf((ax_v * ax_v) + (ay_v * ay_v) + (az_v * az_v));
    const float gyro_str_v = sqrtf((gx_v * gx_v) + (gy_v * gy_v) + (gz_v * gz_v));

    if (ax) *ax = ax_v;
    if (ay) *ay = ay_v;
    if (az) *az = az_v;
    if (gx) *gx = gx_v;
    if (gy) *gy = gy_v;
    if (gz) *gz = gz_v;
    if (acc_strength) *acc_strength = acc_str_v;
    if (gyro_strength) *gyro_strength = gyro_str_v;

    ESP_LOGD(TAG, "imu read: acc=%.3f gyro=%.1f", acc_str_v, gyro_str_v);
    return true;
}

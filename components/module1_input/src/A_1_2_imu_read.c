/**
 * A_1_2: IMU数据读取
 * 【施工中】队员A负责
 */
#include "board_pins.h"
#include "m1_protocol.h"
#include "esp_log.h"
#include "bmi270.h"
#include "bmi2.h"

static struct bmi2_dev bmi_dev;
static uint8_t bmi_addr = BOARD_BMI270_ADDR;

// static const char *TAG = "A_1_2_IMU";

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

    ESP_ERROR_CHECK(
        i2c_param_config(
            BOARD_I2C_PORT,
            &cfg));

    return i2c_driver_install(
            BOARD_I2C_PORT,
            I2C_MODE_MASTER,
            0,
            0,
            0);
}

static void i2c_scan(void)
{
    ESP_LOGI(TAG, "I2C scan start");

    for (uint8_t addr = 1; addr < 127; addr++)
    {
        if (i2c_master_probe(
                BOARD_I2C_PORT,
                addr,
                50) == ESP_OK)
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

    return true;
}

bool A_1_2_imu_read(float *ax, float *ay, float *az,
                     float *gx, float *gy, float *gz,
                     float *acc_strength, float *gyro_strength)
{
    if (ax) *ax = 0.0f;
    if (ay) *ay = 0.0f;
    if (az) *az = 1.0f;
    if (gx) *gx = 0.0f;
    if (gy) *gy = 0.0f;
    if (gz) *gz = 0.0f;
    if (acc_strength) *acc_strength = 1.0f;
    if (gyro_strength) *gyro_strength = 0.0f;
    ESP_LOGD(TAG, "mock read: acc=%.2f gyro=%.1f",
             acc_strength ? *acc_strength : 0,
             gyro_strength ? *gyro_strength : 0);
    return true;
}

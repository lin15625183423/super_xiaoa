/**
 * A_1_7: 环境数据读取
 * 【施工中】队员B负责
 */
#include "board_pins.h"
#include "m1_protocol.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "driver/i2c.h"
#include <string.h>

static const char *TAG = "A_1_7_ENV";
#define ENV_UPDATE_INTERVAL_MS 5000
#define ENV_EVENT_INTERVAL_MS  30000

extern void m1_update_env_cache(float temp, float humi, float pres, float gas, m1_env_level_t level);
extern int64_t m1_get_last_env_update_ms(void);
extern void m1_set_last_env_update_ms(int64_t ms);
extern int64_t m1_get_last_env_event_ms(void);
extern void m1_set_last_env_event_ms(int64_t ms);
extern bool m1_get_env(float *temperature, float *humidity,
                       float *pressure, float *gas_resistance,
                       m1_env_level_t *env_level);

static int64_t now_ms(void) { return (int64_t)(xTaskGetTickCount() * portTICK_PERIOD_MS); }

static m1_env_level_t compute_env_level(float temperature, float humidity, float gas_resistance)
{
    if (temperature >= 30.0f)     return ENV_HOT;
    if (humidity <= 35.0f)        return ENV_DRY;
    if (humidity >= 75.0f)        return ENV_HUMID;
    if (gas_resistance < 6000.0f) return ENV_BAD;
    return ENV_GOOD;
}

static bool s_i2c_inited = false;
static bool s_bme_present = false;

static esp_err_t env_i2c_init(void)
{
    if (s_i2c_inited) return ESP_OK;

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
    if (drv_err != ESP_OK && drv_err != ESP_ERR_INVALID_STATE) return drv_err;

    s_i2c_inited = true;
    return ESP_OK;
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

bool A_1_7_env_init(void)
{
    if (env_i2c_init() != ESP_OK)
    {
        ESP_LOGE(TAG, "i2c init failed");
        s_bme_present = false;
        return false;
    }

    s_bme_present = (i2c_probe_addr(BOARD_I2C_PORT, BOARD_BME690_ADDR, pdMS_TO_TICKS(50)) == ESP_OK);
    ESP_LOGI(TAG, "bme690 present=%d (addr=0x%02X)", (int)s_bme_present, BOARD_BME690_ADDR);

    return true;
}

bool A_1_7_env_read(float *temperature, float *humidity,
                     float *pressure, float *gas_resistance,
                     m1_env_level_t *env_level)
{
    if (!s_bme_present)
    {
        float t = 26.0f, h = 55.0f, p = 1012.0f, g = 12000.0f;
        m1_env_level_t level = compute_env_level(t, h, g);
        if (temperature)    *temperature = t;
        if (humidity)       *humidity = h;
        if (pressure)       *pressure = p;
        if (gas_resistance) *gas_resistance = g;
        if (env_level)      *env_level = level;
        ESP_LOGD(TAG, "mock env (no sensor): T=%.1f H=%.1f level=%d", t, h, level);
        return true;
    }

    return false;
}

bool A_1_7_env_update_event(m1_event_t *event)
{
    if (event == NULL) return false;
    int64_t t = now_ms();
    if (t - m1_get_last_env_update_ms() >= ENV_UPDATE_INTERVAL_MS) {
        m1_set_last_env_update_ms(t);
        float temp, humi, pres, gas;
        m1_env_level_t level;
        if (A_1_7_env_read(&temp, &humi, &pres, &gas, &level)) {
            m1_update_env_cache(temp, humi, pres, gas, level);
        }
    }
    int64_t last_evt = m1_get_last_env_event_ms();
    if (last_evt > 0 && (t - last_evt) < ENV_EVENT_INTERVAL_MS) return false;
    m1_set_last_env_event_ms(t);
    event->code = M1_C1_DATA;
    event->confidence = 100;
    event->timestamp_ms = (uint32_t)t;
    m1_get_env(&event->temperature, &event->humidity,
               &event->pressure, &event->gas_resistance,
               &event->env_level);
    ESP_LOGD(TAG, "env data event: T=%.1f H=%.1f level=%d",
             event->temperature, event->humidity, event->env_level);
    return true;
}

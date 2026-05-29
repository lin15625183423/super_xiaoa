/**
 * A_1_1: 事件队列管理
 * 【已完成，不需改动】
 */

#include "board_pins.h"
#include "m1_input.h"
#include "m1_protocol.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include <string.h>

static const char *TAG = "M1";

/* ===== 内部状态 ===== */
static bool s_m1_inited = false;

/* 环境缓存（由A_1_7更新） */
static float s_env_temperature = 26.0f;
static float s_env_humidity = 55.0f;
static float s_env_pressure = 1012.0f;
static float s_env_gas_resistance = 12000.0f;
static m1_env_level_t s_env_level = ENV_GOOD;

/* idle 计时 */
static int64_t s_last_active_ms = 0;
static bool s_b4_20_fired = false;
static bool s_b4_40_fired = false;
static bool s_b4_60_fired = false;
static bool s_b3_fired = false;

/* env 更新计时 */
static int64_t s_last_env_update_ms = 0;
static int64_t s_last_env_event_ms = 0;

/* ===== 前向声明 ===== */
extern bool A_1_2_imu_init(void);
extern bool A_1_2_imu_read(float *ax, float *ay, float *az,
                            float *gx, float *gy, float *gz,
                            float *acc_strength, float *gyro_strength);
extern bool A_1_3_detect_shake(m1_event_t *event);
extern bool A_1_4_detect_picked_up(m1_event_t *event);
extern bool A_1_5_idle_timer_get_event(m1_event_t *event);
extern void A_1_5_idle_timer_mark_active(void);
extern bool A_1_6_sleep_candidate_get_event(m1_event_t *event);
extern bool A_1_7_env_init(void);
extern bool A_1_7_env_read(float *temperature, float *humidity,
                            float *pressure, float *gas_resistance,
                            m1_env_level_t *env_level);
extern bool A_1_7_env_update_event(m1_event_t *event);
extern bool A_1_8_button_init(void);
extern bool A_1_8_button_get_event(m1_event_t *event);
extern bool A_1_9_sensor_error_get_event(m1_event_t *event);

static int64_t now_ms(void)
{
    return (int64_t)(xTaskGetTickCount() * portTICK_PERIOD_MS);
}

void m1_init(void)
{
    ESP_LOGI(TAG, "init start");

    /* 初始化各传感器驱动 */
    A_1_2_imu_init();       /* BMI270 IMU */
    A_1_7_env_init();       /* BME690 环境 */
    A_1_8_button_init();    /* Boot按键 GPIO */

    s_m1_inited = true;
    s_last_active_ms = now_ms();
    s_last_env_update_ms = now_ms();
    s_last_env_event_ms = 0;

    s_b4_20_fired = false;
    s_b4_40_fired = false;
    s_b4_60_fired = false;
    s_b3_fired = false;

    ESP_LOGI(TAG, "init success");
}

bool m1_get_event(m1_event_t *event, uint32_t timeout_ms)
{
    if (!s_m1_inited || event == NULL) {
        return false;
    }

    memset(event, 0, sizeof(m1_event_t));

    /* 优先级顺序：传感器错误 > 摇晃 > 拿起 > 按键 > idle timer > 睡觉 > 环境数据 */

    if (A_1_9_sensor_error_get_event(event)) return true;
    if (A_1_3_detect_shake(event))           return true;
    if (A_1_4_detect_picked_up(event))       return true;
    if (A_1_8_button_get_event(event))       return true;
    if (A_1_5_idle_timer_get_event(event))   return true;
    if (A_1_6_sleep_candidate_get_event(event)) return true;
    if (A_1_7_env_update_event(event))       return true;

    return false;
}

bool m1_get_env(float *temperature, float *humidity,
                float *pressure, float *gas_resistance,
                m1_env_level_t *env_level)
{
    /* 优先从A_1_7读取真实数据，失败则返回缓存 */
    if (A_1_7_env_read(temperature, humidity, pressure, gas_resistance, env_level)) {
        if (temperature)    s_env_temperature = *temperature;
        if (humidity)       s_env_humidity = *humidity;
        if (pressure)       s_env_pressure = *pressure;
        if (gas_resistance) s_env_gas_resistance = *gas_resistance;
        if (env_level)      s_env_level = *env_level;
        return true;
    }
    /* 读取失败，返回上次缓存 */
    if (temperature)    *temperature = s_env_temperature;
    if (humidity)       *humidity = s_env_humidity;
    if (pressure)       *pressure = s_env_pressure;
    if (gas_resistance) *gas_resistance = s_env_gas_resistance;
    if (env_level)      *env_level = s_env_level;
    return true;
}

void m1_mark_active(void)
{
    s_last_active_ms = now_ms();
    s_b4_20_fired = false;
    s_b4_40_fired = false;
    s_b4_60_fired = false;
    s_b3_fired = false;
    ESP_LOGI(TAG, "_IDLE] mark active, reset");
}

/* ===== 以下函数给 A_1_5 / A_1_6 / A_1_7 共享 ===== */

int64_t m1_get_last_active_ms(void)
{
    return s_last_active_ms;
}

bool m1_get_b4_fired(int threshold)
{
    switch (threshold) {
    case 20: return s_b4_20_fired;
    case 40: return s_b4_40_fired;
    case 60: return s_b4_60_fired;
    default: return true;
    }
}

void m1_set_b4_fired(int threshold)
{
    switch (threshold) {
    case 20: s_b4_20_fired = true; break;
    case 40: s_b4_40_fired = true; break;
    case 60: s_b4_60_fired = true; break;
    }
}

bool m1_get_b3_fired(void)
{
    return s_b3_fired;
}

void m1_set_b3_fired(void)
{
    s_b3_fired = true;
}

void m1_update_env_cache(float temp, float humi, float pres, float gas, m1_env_level_t level)
{
    s_env_temperature = temp;
    s_env_humidity = humi;
    s_env_pressure = pres;
    s_env_gas_resistance = gas;
    s_env_level = level;
}

int64_t m1_get_last_env_update_ms(void)
{
    return s_last_env_update_ms;
}

void m1_set_last_env_update_ms(int64_t ms)
{
    s_last_env_update_ms = ms;
}

int64_t m1_get_last_env_event_ms(void)
{
    return s_last_env_event_ms;
}

void m1_set_last_env_event_ms(int64_t ms)
{
    s_last_env_event_ms = ms;
}

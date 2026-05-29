/**
 * A_1_9: 传感器异常检测
 * 【已完成，等真实驱动自动生效】
 */
#include "m1_protocol.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

static const char *TAG = "A_1_9_ERR";
#define ERROR_THROTTLE_MS 5000
static int64_t s_last_error_ms = -ERROR_THROTTLE_MS;
static int64_t now_ms(void) { return (int64_t)(xTaskGetTickCount() * portTICK_PERIOD_MS); }

extern bool A_1_2_imu_read(float *ax, float *ay, float *az,
                            float *gx, float *gy, float *gz,
                            float *acc_strength, float *gyro_strength);
extern bool A_1_7_env_read(float *temperature, float *humidity,
                            float *pressure, float *gas_resistance,
                            m1_env_level_t *env_level);

bool A_1_9_sensor_error_get_event(m1_event_t *event)
{
    if (event == NULL) return false;

    /* 检查IMU */
    float ax, ay, az, gx, gy, gz, acc, gyro;
    bool imu_ok = A_1_2_imu_read(&ax, &ay, &az, &gx, &gy, &gz, &acc, &gyro);

    /* 检查环境传感器 */
    float t, h, p, g;
    m1_env_level_t lv;
    bool env_ok = A_1_7_env_read(&t, &h, &p, &g, &lv);

    /* 任一失败则上报 */
    if (!imu_ok || !env_ok) {
        int64_t now = now_ms();
        if (now - s_last_error_ms < ERROR_THROTTLE_MS) return false;
        s_last_error_ms = now;
        event->code = M1_SENSOR_ERR;
        event->confidence = 100;
        event->timestamp_ms = (uint32_t)now;
        ESP_LOGW(TAG, "sensor error: imu=%d env=%d", imu_ok, env_ok);
        return true;
    }
    return false;
}

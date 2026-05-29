/**
 * A_1_3: 摇晃检测
 * 【已完成，等A_1_2真实IMU数据自动生效】
 */
#include "m1_protocol.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

static const char *TAG = "A_1_3_SHAKE";
#define SHAKE_ACC_THRESHOLD  2.2f
#define SHAKE_GYRO_THRESHOLD 180.0f
#define SHAKE_COOLDOWN_MS    3000

static int64_t s_last_shake_ms = -SHAKE_COOLDOWN_MS;

extern bool A_1_2_imu_read(float *ax, float *ay, float *az,
                            float *gx, float *gy, float *gz,
                            float *acc_strength, float *gyro_strength);

static int64_t now_ms(void) { return (int64_t)(xTaskGetTickCount() * portTICK_PERIOD_MS); }

bool A_1_3_detect_shake(m1_event_t *event)
{
    if (event == NULL) return false;
    float ax, ay, az, gx, gy, gz, acc_str, gyro_str;
    if (!A_1_2_imu_read(&ax, &ay, &az, &gx, &gy, &gz, &acc_str, &gyro_str)) return false;
    int64_t t = now_ms();
    if (t - s_last_shake_ms < SHAKE_COOLDOWN_MS) return false;
    if (acc_str > SHAKE_ACC_THRESHOLD || gyro_str > SHAKE_GYRO_THRESHOLD) {
        s_last_shake_ms = t;
        event->code = M1_A2;
        event->confidence = 90;
        event->timestamp_ms = (uint32_t)t;
        event->acc_strength = acc_str;
        event->gyro_strength = gyro_str;
        ESP_LOGI(TAG, "shake detected! acc=%.2f gyro=%.1f", acc_str, gyro_str);
        return true;
    }
    return false;
}

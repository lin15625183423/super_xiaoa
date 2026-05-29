/**
 * A_1_4: 拿起检测
 * 【已完成，等A_1_2真实IMU数据自动生效】
 */
#include "m1_protocol.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

static const char *TAG = "A_1_4_PICKUP";
#define PICKUP_GYRO_THRESHOLD   60.0f
#define PICKUP_ACC_DELTA        0.25f
#define PICKUP_COOLDOWN_MS      2000
#define PICKUP_MOVING_TIMEOUT_MS 3000

typedef enum { PICKUP_TABLE, PICKUP_MOVING, PICKUP_HELD } pickup_state_t;
static pickup_state_t s_pickup_state = PICKUP_TABLE;
static int64_t s_moving_start_ms = 0;
static int64_t s_last_pickup_ms = -PICKUP_COOLDOWN_MS;
static float s_stable_az = 1.0f;

extern bool A_1_2_imu_read(float *ax, float *ay, float *az,
                            float *gx, float *gy, float *gz,
                            float *acc_strength, float *gyro_strength);
static int64_t now_ms(void) { return (int64_t)(xTaskGetTickCount() * portTICK_PERIOD_MS); }

bool A_1_4_detect_picked_up(m1_event_t *event)
{
    if (event == NULL) return false;
    float ax, ay, az, gx, gy, gz, acc_str, gyro_str;
    if (!A_1_2_imu_read(&ax, &ay, &az, &gx, &gy, &gz, &acc_str, &gyro_str)) return false;
    int64_t t = now_ms();
    if (t - s_last_pickup_ms < PICKUP_COOLDOWN_MS) return false;
    bool is_moving = (gyro_str > PICKUP_GYRO_THRESHOLD) ||
                     (acc_str > 1.0f ? (acc_str - 1.0f) : (1.0f - acc_str)) > PICKUP_ACC_DELTA;
    switch (s_pickup_state) {
    case PICKUP_TABLE:
        if (is_moving) { s_pickup_state = PICKUP_MOVING; s_moving_start_ms = t; }
        break;
    case PICKUP_MOVING:
        if (!is_moving) {
            float az_delta = az > s_stable_az ? (az - s_stable_az) : (s_stable_az - az);
            if (az_delta > 0.2f) { s_pickup_state = PICKUP_HELD; s_stable_az = az; }
            else { s_pickup_state = PICKUP_TABLE; }
        }
        if (t - s_moving_start_ms > PICKUP_MOVING_TIMEOUT_MS) s_pickup_state = PICKUP_TABLE;
        break;
    case PICKUP_HELD:
        s_last_pickup_ms = t;
        s_pickup_state = PICKUP_TABLE;
        s_stable_az = az;
        event->code = M1_A1;
        event->confidence = 80;
        event->timestamp_ms = (uint32_t)t;
        event->acc_strength = acc_str;
        ESP_LOGI(TAG, "picked up detected! acc=%.2f", acc_str);
        return true;
    }
    return false;
}

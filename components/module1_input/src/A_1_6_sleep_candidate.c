/**
 * A_1_6: 睡觉候选
 * 【已完成，不需改动】
 */
#include "m1_protocol.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

static const char *TAG = "A_1_6_SLEEP";
#define SLEEP_IDLE_THRESHOLD_S 65

extern int64_t m1_get_last_active_ms(void);
extern bool m1_get_b3_fired(void);
extern void m1_set_b3_fired(void);

static int64_t now_ms(void) { return (int64_t)(xTaskGetTickCount() * portTICK_PERIOD_MS); }

bool A_1_6_sleep_candidate_get_event(m1_event_t *event)
{
    if (event == NULL) return false;
    int64_t idle_ms = now_ms() - m1_get_last_active_ms();
    uint32_t idle_s = (uint32_t)(idle_ms / 1000);
    if (idle_s >= SLEEP_IDLE_THRESHOLD_S && !m1_get_b3_fired()) {
        m1_set_b3_fired();
        event->code = M1_B3; event->idle_time_s = idle_s;
        event->confidence = 100; event->timestamp_ms = (uint32_t)now_ms();
        ESP_LOGI(TAG, "sleep candidate, idle=%lus", (unsigned long)idle_s);
        return true;
    }
    return false;
}

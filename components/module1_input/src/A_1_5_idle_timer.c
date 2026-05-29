/**
 * A_1_5: 无互动计时
 * 【已完成，不需改动】
 */
#include "m1_protocol.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

static const char *TAG = "M1_IDLE";

extern int64_t m1_get_last_active_ms(void);
extern bool m1_get_b4_fired(int threshold);
extern void m1_set_b4_fired(int threshold);

static int64_t now_ms(void) { return (int64_t)(xTaskGetTickCount() * portTICK_PERIOD_MS); }

bool A_1_5_idle_timer_get_event(m1_event_t *event)
{
    if (event == NULL) return false;
    int64_t idle_ms = now_ms() - m1_get_last_active_ms();
    uint32_t idle_s = (uint32_t)(idle_ms / 1000);

    if (idle_s >= 60 && !m1_get_b4_fired(60)) {
        m1_set_b4_fired(60);
        event->code = M1_B4_60; event->idle_time_s = idle_s;
        event->confidence = 100; event->timestamp_ms = (uint32_t)now_ms();
        ESP_LOGI(TAG, "idle_time=%lus event=M1_B4_60", (unsigned long)idle_s);
        return true;
    }
    if (idle_s >= 40 && !m1_get_b4_fired(40)) {
        m1_set_b4_fired(40);
        event->code = M1_B4_40; event->idle_time_s = idle_s;
        event->confidence = 100; event->timestamp_ms = (uint32_t)now_ms();
        ESP_LOGI(TAG, "idle_time=%lus event=M1_B4_40", (unsigned long)idle_s);
        return true;
    }
    if (idle_s >= 20 && !m1_get_b4_fired(20)) {
        m1_set_b4_fired(20);
        event->code = M1_B4_20; event->idle_time_s = idle_s;
        event->confidence = 100; event->timestamp_ms = (uint32_t)now_ms();
        ESP_LOGI(TAG, "idle_time=%lus event=M1_B4_20", (unsigned long)idle_s);
        return true;
    }
    return false;
}

void A_1_5_idle_timer_mark_active(void) { /* 由 m1_mark_active() 统一处理 */ }

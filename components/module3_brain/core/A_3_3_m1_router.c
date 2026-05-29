/**
 * A_3_3: 模块1事件路由
 * 【不需改动 - 已完成】
 */
#include "xiaoa_core_internal.h"
#include "m1_input.h"
#include "personality.h"
#include "esp_log.h"

static const char *TAG = "A_3_3";

void A_3_3_handle_m1_event(const m1_event_t *event)
{
    if (!event) return;

    switch (event->code) {
    case M1_A1:
        m1_mark_active();
        ESP_LOGI(TAG, "M1_A1 -> FUNC_A1");
        A_3_7_dispatch_cmd(FUNC_A1, NULL);
        break;

    case M1_A2:
        m1_mark_active();
        ESP_LOGI(TAG, "M1_A2 -> FUNC_A2");
        A_3_7_dispatch_cmd(FUNC_A2, NULL);
        break;

    case M1_B4_20:
        ESP_LOGI(TAG, "M1_B4_20 -> FUNC_B4_20");
        A_3_7_dispatch_cmd(FUNC_B4_20, NULL);
        break;

    case M1_B4_40:
        ESP_LOGI(TAG, "M1_B4_40 -> FUNC_B4_40");
        A_3_7_dispatch_cmd(FUNC_B4_40, NULL);
        break;

    case M1_B4_60:
        ESP_LOGI(TAG, "M1_B4_60 -> FUNC_B4_60");
        A_3_7_dispatch_cmd(FUNC_B4_60, NULL);
        break;

    case M1_B3:
        ESP_LOGI(TAG, "M1_B3 -> FUNC_B3");
        A_3_7_dispatch_cmd(FUNC_B3, NULL);
        break;

    case M1_C1_DATA:
        /* 只保存环境数据，不主动播报 */
        g_ctx.latest_temperature = event->temperature;
        g_ctx.latest_humidity = event->humidity;
        g_ctx.latest_pressure = event->pressure;
        g_ctx.latest_gas_resistance = event->gas_resistance;
        g_ctx.latest_env_level = event->env_level;
        ESP_LOGI(TAG, "M1_C1_DATA saved: T=%.1f H=%.1f level=%d",
                 g_ctx.latest_temperature, g_ctx.latest_humidity, g_ctx.latest_env_level);
        break;

    case M1_BTN_SHORT:
        m1_mark_active();
        g_ctx.personality_id++;
        if (g_ctx.personality_id > 5) g_ctx.personality_id = 1;
        personality_save(g_ctx.personality_id);
        ESP_LOGI(TAG, "BTN_SHORT -> personality_id=%d", g_ctx.personality_id);
        break;

    case M1_BTN_LONG:
        m1_mark_active();
        personality_save(g_ctx.personality_id);
        ESP_LOGI(TAG, "BTN_LONG -> persona confirm id=%d", g_ctx.personality_id);
        A_3_7_dispatch_cmd(FUNC_PERSONA_CONFIRM, NULL);
        break;

    case M1_SENSOR_ERR:
        ESP_LOGW(TAG, "M1_SENSOR_ERR -> fallback");
        A_3_9_fallback("M1_SENSOR_ERR");
        break;

    default:
        break;
    }
}

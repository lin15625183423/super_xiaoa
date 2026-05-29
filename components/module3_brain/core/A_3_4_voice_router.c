/**
 * A_3_4: 语音文字路由
 * 【不需改动 - 已完成】
 */
#include "xiaoa_core_internal.h"
#include "m1_input.h"
#include "esp_log.h"
#include <string.h>

static const char *TAG = "A_3_4";

#define VOICE_CONFIDENCE_THRESHOLD 30

static const char *env_keywords[] = {
    "现在空气怎么样", "空气质量怎么样", "现在环境怎么样",
    "温度怎么样", "湿度怎么样", NULL
};
static const char *fan_on_keywords[] = {
    "打开风扇", "开一下风扇", "开风扇", NULL
};
static const char *fan_off_keywords[] = {
    "关闭风扇", "关掉风扇", "关风扇", NULL
};

static bool text_contains(const char *text, const char *const kw[])
{
    if (!text) return false;
    for (int i = 0; kw[i]; i++) {
        if (strstr(text, kw[i])) return true;
    }
    return false;
}

void A_3_4_handle_voice_text(const char *text, uint8_t confidence)
{
    if (!text || strlen(text) == 0 || confidence < VOICE_CONFIDENCE_THRESHOLD) {
        ESP_LOGW(TAG, "VOICE_LOW_CONFIDENCE or empty");
        A_3_9_fallback("VOICE_LOW_CONFIDENCE");
        return;
    }

    ESP_LOGI(TAG, "voice text: \"%s\" conf=%d", text, confidence);

    /* 环境查询 */
    if (text_contains(text, env_keywords)) {
        m1_mark_active();
        float t, h, p, g;
        m1_env_level_t level;
        if (m1_get_env(&t, &h, &p, &g, &level)) {
            xiaoa_func_t func = FUNC_C1_GOOD;
            switch (level) {
            case ENV_HOT:    func = FUNC_C1_HOT;  break;
            case ENV_DRY:    func = FUNC_C1_DRY;  break;
            case ENV_HUMID:  func = FUNC_C1_BAD;  break;
            case ENV_BAD:    func = FUNC_C1_BAD;  break;
            case ENV_UNKNOWN:func = FUNC_C1_BAD;  break;
            default:         func = FUNC_C1_GOOD; break;
            }
            ESP_LOGI(TAG, "env query -> %s", xiaoa_func_to_name(func));
            A_3_7_dispatch_cmd(func, NULL);
        } else {
            A_3_9_fallback("ENV_READ_FAIL");
        }
        return;
    }

    /* 开风扇 */
    if (text_contains(text, fan_on_keywords)) {
        m1_mark_active();
        ESP_LOGI(TAG, "fan on -> D1");
        A_3_7_dispatch_cmd(FUNC_D1, NULL);
        return;
    }

    /* 关风扇 */
    if (text_contains(text, fan_off_keywords)) {
        m1_mark_active();
        ESP_LOGI(TAG, "fan off -> D2");
        A_3_7_dispatch_cmd(FUNC_D2, NULL);
        return;
    }

    /* 其他 -> AI */
    m1_mark_active();
    ESP_LOGI(TAG, "open question -> E2 AI");
    A_3_8_start_ai_flow(text);
}

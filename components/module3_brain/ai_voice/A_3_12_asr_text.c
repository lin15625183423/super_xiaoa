/**
 * A_3_12: ASR识别辅助
 * 【不需改动 - 与A_3_11联动，队员E一并处理】
 */
#include "xiaoa_core.h"
#include "esp_log.h"
#include <string.h>

static const char *TAG = "M3_ASR";

void A_3_12_mock_asr_text(const char *text, uint8_t confidence)
{
    if (text && strlen(text) > 0) {
        ESP_LOGI(TAG, "mock asr: \"%s\" conf=%d", text, confidence);
        xiaoa_core_post_voice_text(text, confidence);
    } else {
        ESP_LOGW(TAG, "mock asr fail");
        xiaoa_core_post_voice_fail();
    }
}

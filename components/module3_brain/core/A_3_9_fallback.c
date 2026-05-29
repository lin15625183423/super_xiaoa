/**
 * A_3_9: 异常兜底
 * 【不需改动 - 已完成】
 */
#include "xiaoa_core_internal.h"
#include "esp_log.h"

static const char *TAG = "A_3_9";

void A_3_9_fallback(const char *reason)
{
    /* 防递归 */
    if (g_ctx.state == S_ERROR) {
        ESP_LOGE(TAG, "already in ERROR, skip fallback: %s", reason ? reason : "(null)");
        return;
    }

    ESP_LOGW(TAG, "FALLBACK reason=%s", reason ? reason : "(null)");
    g_ctx.ai_busy = false;
    A_3_7_dispatch_cmd(FUNC_F1, reason);
}

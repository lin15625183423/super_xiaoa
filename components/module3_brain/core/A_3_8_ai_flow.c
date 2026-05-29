/**
 * A_3_8: AI流程调度
 * 【不需改动 - 已完成】
 */
#include "xiaoa_core_internal.h"
#include "voice_adapter.h"
#include "ai_client.h"
#include "esp_log.h"
#include <string.h>

static const char *TAG = "A_3_8";

#define AI_TIMEOUT_MS 25000

bool A_3_8_start_ai_flow(const char *question)
{
    if (!question || strlen(question) == 0) {
        A_3_9_fallback("AI_EMPTY_QUESTION");
        return false;
    }

    strncpy(g_ctx.current_question, question, sizeof(g_ctx.current_question) - 1);
    g_ctx.current_question[sizeof(g_ctx.current_question) - 1] = '\0';

    g_ctx.ai_busy = true;
    g_ctx.ai_start_ms = core_now_ms();

    A_3_7_dispatch_cmd(FUNC_E2_THINKING, NULL);

    if (!ai_client_start(question, g_ctx.personality_id)) {
        g_ctx.ai_busy = false;
        A_3_9_fallback("AI_START_FAIL");
        return false;
    }

    ESP_LOGI(TAG, "AI flow started: \"%s\"", question);
    return true;
}

void A_3_8_poll_ai(void)
{
    if (g_ctx.state != S_THINKING || !g_ctx.ai_busy) return;

    char reply[512] = {0};
    bool done = false;
    bool failed = false;

    ai_client_poll(reply, sizeof(reply), &done, &failed);

    if (failed) {
        g_ctx.ai_busy = false;
        A_3_9_fallback("AI_FAILED");
        return;
    }

    if (done) {
        if (strlen(reply) == 0) {
            g_ctx.ai_busy = false;
            A_3_9_fallback("AI_EMPTY");
            return;
        }

        /* AI成功 */
        strncpy(g_ctx.ai_reply, reply, sizeof(g_ctx.ai_reply) - 1);
        g_ctx.ai_reply[sizeof(g_ctx.ai_reply) - 1] = '\0';
        g_ctx.ai_busy = false;

        ESP_LOGI(TAG, "AI reply: \"%s\"", reply);
        A_3_7_dispatch_cmd(FUNC_E2_SPEAKING, reply);

        if (!tts_play_text(reply)) {
            A_3_9_fallback("TTS_START_FAIL");
        }
    }

    /* 超时检查 */
    if (g_ctx.ai_busy && (core_now_ms() - g_ctx.ai_start_ms) >= AI_TIMEOUT_MS) {
        g_ctx.ai_busy = false;
        A_3_9_fallback("AI_TIMEOUT");
    }
}

void A_3_8_handle_tts_done(void)
{
    if (g_ctx.state == S_SPEAKING) {
        ESP_LOGI(TAG, "TTS done -> B1");
        A_3_7_dispatch_cmd(FUNC_B1, NULL);
    }
}

void A_3_8_handle_tts_fail(void)
{
    A_3_9_fallback("TTS_FAIL");
}

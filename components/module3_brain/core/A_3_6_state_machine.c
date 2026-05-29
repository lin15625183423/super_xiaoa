/**
 * A_3_6: 状态机与优先级判断
 * 【不需改动 - 已完成】
 */
#include "xiaoa_core_internal.h"
#include "expression.h"
#include "voice_adapter.h"
#include "esp_log.h"

static const char *TAG = "A_3_6";

bool A_3_6_can_run_func(xiaoa_func_t func)
{
    xiaoa_state_t st = g_ctx.state;
    int64_t now = core_now_ms();

    /* F1 任何时候允许 */
    if (func == FUNC_F1) return true;

    /* A2 冷却3秒 */
    if (func == FUNC_A2) {
        if (now - g_ctx.last_a2_ms < 3000) {
            ESP_LOGI(TAG, "A2 cooldown blocked");
            return false;
        }
    }

    /* A1 冷却2秒 */
    if (func == FUNC_A1) {
        if (now - g_ctx.last_a1_ms < 2000) {
            ESP_LOGI(TAG, "A1 cooldown blocked");
            return false;
        }
    }

    /* S_THINKING / S_SPEAKING 不允许 B3/B4 打断 */
    if ((st == S_THINKING || st == S_SPEAKING) &&
        (func == FUNC_B3 || func == FUNC_B4_20 || func == FUNC_B4_40 || func == FUNC_B4_60)) {
        ESP_LOGI(TAG, "B3/B4 blocked in %s", xiaoa_state_to_name(st));
        return false;
    }

    /* B2 只允许 S_IDLE */
    if (func == FUNC_B2 && st != S_IDLE) {
        ESP_LOGI(TAG, "B2 only in IDLE, current=%s", xiaoa_state_to_name(st));
        return false;
    }

    /* B3 只允许 S_IDLE 且模块2不忙且AI不忙 */
    if (func == FUNC_B3) {
        if (st != S_IDLE || expression_is_busy() || g_ctx.ai_busy) {
            ESP_LOGI(TAG, "B3 blocked: state=%s m2=%d ai=%d",
                     xiaoa_state_to_name(st), expression_is_busy(), g_ctx.ai_busy);
            return false;
        }
    }

    /* 低优先级在模块2忙时丢弃 */
    if (expression_is_busy()) {
        expression_cmd_t cmd = A_3_5_make_cmd(func, NULL);
        if (!cmd.force) {
            ESP_LOGI(TAG, "drop low priority func=%s (module2 busy)", xiaoa_func_to_name(func));
            return false;
        }
    }

    return true;
}

void A_3_6_enter_state(xiaoa_state_t next_state)
{
    if (g_ctx.state == next_state) return;
    ESP_LOGI(TAG, "state: %s -> %s", xiaoa_state_to_name(g_ctx.state), xiaoa_state_to_name(next_state));
    g_ctx.state = next_state;
    g_ctx.state_enter_ms = core_now_ms();
}

void A_3_6_on_dispatched(xiaoa_func_t func, int hold_ms)
{
    g_ctx.current_hold_ms = hold_ms;

    /* 状态映射 */
    switch (func) {
    case FUNC_A1:              A_3_6_enter_state(S_LOCAL_REACT); g_ctx.last_a1_ms = core_now_ms(); break;
    case FUNC_A2:              A_3_6_enter_state(S_DIZZY); g_ctx.last_a2_ms = core_now_ms(); break;
    case FUNC_B1:              A_3_6_enter_state(S_IDLE); break;
    case FUNC_B2:              A_3_6_enter_state(S_BLINK); break;
    case FUNC_B3:              A_3_6_enter_state(S_SLEEP); break;
    case FUNC_B4_20:
    case FUNC_B4_40:
    case FUNC_B4_60:
    case FUNC_C1_GOOD:
    case FUNC_C1_BAD:
    case FUNC_C1_HOT:
    case FUNC_C1_DRY:
    case FUNC_D1:
    case FUNC_D2:
    case FUNC_PERSONA_CONFIRM: A_3_6_enter_state(S_LOCAL_REACT); break;
    case FUNC_E1:              A_3_6_enter_state(S_WAKEUP); break;
    case FUNC_E2_THINKING:     A_3_6_enter_state(S_THINKING); break;
    case FUNC_E2_SPEAKING:     A_3_6_enter_state(S_SPEAKING); break;
    case FUNC_F1:              A_3_6_enter_state(S_ERROR); break;
    default:                   break;
    }

    /* fan 状态跟踪 */
    if (func == FUNC_D1) g_ctx.fan_is_on = true;
    if (func == FUNC_D2) g_ctx.fan_is_on = false;
}

void A_3_6_core_tick(void)
{
    int64_t now = core_now_ms();
    int64_t elapsed = now - g_ctx.state_enter_ms;

    switch (g_ctx.state) {
    case S_BLINK:
        if (g_ctx.current_hold_ms > 0 && elapsed >= g_ctx.current_hold_ms) {
            A_3_7_dispatch_cmd(FUNC_B1, NULL);
        }
        break;

    case S_LOCAL_REACT:
        if (g_ctx.current_hold_ms > 0 && elapsed >= g_ctx.current_hold_ms) {
            A_3_7_dispatch_cmd(FUNC_B1, NULL);
        }
        break;

    case S_DIZZY:
        if (g_ctx.current_hold_ms > 0 && elapsed >= g_ctx.current_hold_ms) {
            A_3_7_dispatch_cmd(FUNC_B1, NULL);
        }
        break;

    case S_ERROR:
        if (g_ctx.current_hold_ms > 0 && elapsed >= g_ctx.current_hold_ms) {
            A_3_7_dispatch_cmd(FUNC_B1, NULL);
        }
        break;

    case S_WAKEUP:
        if (g_ctx.current_hold_ms > 0 && elapsed >= g_ctx.current_hold_ms) {
            A_3_6_enter_state(S_LISTENING);
            g_ctx.module2_busy = false;
            g_ctx.listen_start_ms = now;
            voice_adapter_start_listening();
        }
        break;

    case S_LISTENING:
        /* 10秒超时 */
        if (elapsed >= 10000) {
            ESP_LOGI(TAG, "LISTENING timeout -> B1");
            A_3_7_dispatch_cmd(FUNC_B1, NULL);
        }
        break;

    case S_THINKING:
        /* 26秒超时（比AI_TIMEOUT_MS的25000ms多1秒余量，确保AI先超时） */
        if (elapsed >= 26000) {
            ESP_LOGW(TAG, "THINKING timeout");
            A_3_9_fallback("AI_TIMEOUT");
        }
        break;

    case S_SPEAKING:
        /* 20秒超时 */
        if (elapsed >= 20000) {
            ESP_LOGW(TAG, "SPEAKING timeout");
            A_3_9_fallback("TTS_TIMEOUT");
        }
        break;

    default:
        break;
    }
}

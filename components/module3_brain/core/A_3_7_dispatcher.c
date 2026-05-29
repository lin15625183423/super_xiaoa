/**
 * A_3_7: 表达指令分发
 * 【不需改动 - 已完成】
 */
#include "xiaoa_core_internal.h"
#include "esp_log.h"

static const char *TAG = "A_3_7";

expression_result_t A_3_7_dispatch_cmd(xiaoa_func_t func, const char *text)
{
    /* 防递归：F1 不再 fallback */
    if (func == FUNC_F1 && g_ctx.state == S_ERROR) {
        ESP_LOGE(TAG, "F1 recursive fallback blocked");
    }

    /* 检查是否允许运行 */
    if (!A_3_6_can_run_func(func)) {
        ESP_LOGI(TAG, "blocked func=%s state=%s", xiaoa_func_to_name(func), xiaoa_state_to_name(g_ctx.state));
        return EXPR_OK;
    }

    /* 生成指令 */
    expression_cmd_t cmd = A_3_5_make_cmd(func, text);
    A_3_5_print_cmd(&cmd);

    /* 模块2忙 + force 判断 */
    bool busy = (expression_is_busy() != 0);
    if (busy && !cmd.force) {
        ESP_LOGI(TAG, "drop low priority func=%s because module2 busy", xiaoa_func_to_name(func));
        return EXPR_OK;
    }
    if (busy && cmd.force) {
        ESP_LOGI(TAG, "force interrupt audio");
        expression_stop_audio();
    }

    /* 执行 */
    expression_result_t result = expression_apply_cmd(cmd);

    switch (result) {
    case EXPR_OK:
        A_3_6_on_dispatched(func, cmd.hold_ms);
        break;
    case EXPR_BUSY_AUDIO:
        ESP_LOGI(TAG, "module2 audio busy, but image/light applied");
        A_3_6_on_dispatched(func, cmd.hold_ms);
        break;
    case EXPR_INVALID_CMD:
    case EXPR_RESOURCE_MISSING:
    case EXPR_FAN_ERROR:
        if (func != FUNC_F1) {
            A_3_9_fallback("MODULE2_ERROR");
        } else {
            ESP_LOGE(TAG, "F1 module2 error, cannot fallback further");
        }
        break;
    }

    return result;
}

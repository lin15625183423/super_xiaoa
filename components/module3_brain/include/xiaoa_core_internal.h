#ifndef XIAOA_CORE_INTERNAL_H
#define XIAOA_CORE_INTERNAL_H

/**
 * CORE 内部共享头文件
 * 声明 core context 和内部函数
 * 只供 module3_brain 内部使用，不对外暴露
 */

#include "xiaoa_core_types.h"
#include "xiaoa_core.h"
#include "m1_protocol.h"
#include "expression.h"
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ===== CORE Context ===== */
typedef struct {
    xiaoa_state_t state;
    int personality_id;
    bool ai_busy;
    bool module2_busy;
    bool fan_is_on;

    uint32_t current_hold_ms;
    int64_t state_enter_ms;
    int64_t last_a1_ms;
    int64_t last_a2_ms;
    int64_t ai_start_ms;
    int64_t listen_start_ms;

    char current_question[256];
    char ai_reply[512];

    float latest_temperature;
    float latest_humidity;
    float latest_pressure;
    float latest_gas_resistance;
    m1_env_level_t latest_env_level;
} xiaoa_core_ctx_t;

/* 全局 context（定义在 A_3_2_core_init.c） */
extern xiaoa_core_ctx_t g_ctx;

/* ===== 辅助函数 ===== */
int64_t core_now_ms(void);

/* ===== A_3_1: 类型工具 ===== */
const char *xiaoa_func_to_name(xiaoa_func_t func);
const char *xiaoa_state_to_name(xiaoa_state_t state);

/* ===== A_3_3: M1路由 ===== */
void A_3_3_handle_m1_event(const m1_event_t *event);

/* ===== A_3_4: 语音路由 ===== */
void A_3_4_handle_voice_text(const char *text, uint8_t confidence);

/* ===== A_3_5: 指令工厂 ===== */
expression_cmd_t A_3_5_make_cmd(xiaoa_func_t func, const char *text);
void A_3_5_print_cmd(const expression_cmd_t *cmd);

/* ===== A_3_6: 状态机 ===== */
bool A_3_6_can_run_func(xiaoa_func_t func);
void A_3_6_enter_state(xiaoa_state_t next_state);
void A_3_6_core_tick(void);
void A_3_6_on_dispatched(xiaoa_func_t func, int hold_ms);

/* ===== A_3_7: 分发 ===== */
expression_result_t A_3_7_dispatch_cmd(xiaoa_func_t func, const char *text);

/* ===== A_3_8: AI流程 ===== */
bool A_3_8_start_ai_flow(const char *question);
void A_3_8_poll_ai(void);
void A_3_8_handle_tts_done(void);
void A_3_8_handle_tts_fail(void);

/* ===== A_3_9: 兜底 ===== */
void A_3_9_fallback(const char *reason);

/* ===== A_3_10: 测试 ===== */
void A_3_10_console_test_line(const char *line);
void A_3_10_console_task(void *arg);

#ifdef __cplusplus
}
#endif

#endif /* XIAOA_CORE_INTERNAL_H */

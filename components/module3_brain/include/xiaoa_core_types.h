#ifndef XIAOA_CORE_TYPES_H
#define XIAOA_CORE_TYPES_H

#include "m1_protocol.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * 作品功能编号
 * 注意：这是作品功能编号，不是开发任务编号(A_x_x)
 */
typedef enum {
    FUNC_NONE = 0,

    FUNC_A1,           /* 被拿起 */
    FUNC_A2,           /* 被摇晃 */

    FUNC_B1,           /* 待机 */
    FUNC_B2,           /* 眨眼 */
    FUNC_B3,           /* 睡觉 */
    FUNC_B4_20,        /* 无互动20秒 */
    FUNC_B4_40,        /* 无互动40秒 */
    FUNC_B4_60,        /* 无互动60秒 */

    FUNC_C1_GOOD,      /* 环境好 */
    FUNC_C1_BAD,       /* 环境差 */
    FUNC_C1_HOT,       /* 环境热 */
    FUNC_C1_DRY,       /* 环境干燥 */

    FUNC_D1,           /* 开风扇 */
    FUNC_D2,           /* 关风扇 */

    FUNC_E1,           /* 语音唤醒 */
    FUNC_E2_THINKING,  /* AI思考中 */
    FUNC_E2_SPEAKING,  /* AI回复中 */

    FUNC_F1,           /* 异常兜底 */

    FUNC_PERSONA_PREVIEW,   /* personality 预览 */
    FUNC_PERSONA_CONFIRM    /* personality 确认 */
} xiaoa_func_t;

/**
 * 系统状态
 * 只允许这些状态，不允许新增
 */
typedef enum {
    S_IDLE = 0,
    S_BLINK,
    S_SLEEP,
    S_LOCAL_REACT,
    S_DIZZY,
    S_WAKEUP,
    S_LISTENING,
    S_THINKING,
    S_SPEAKING,
    S_ERROR
} xiaoa_state_t;

/**
 * CORE 输入类型
 */
typedef enum {
    CORE_INPUT_NONE = 0,

    CORE_INPUT_M1_EVENT,

    CORE_INPUT_VOICE_WAKEUP,
    CORE_INPUT_VOICE_TEXT,
    CORE_INPUT_VOICE_FAIL,

    CORE_INPUT_AI_OK,
    CORE_INPUT_AI_TIMEOUT,
    CORE_INPUT_AI_EMPTY,
    CORE_INPUT_AI_NET_ERR,

    CORE_INPUT_TTS_DONE,
    CORE_INPUT_TTS_FAIL,

    CORE_INPUT_MODULE2_DONE,
    CORE_INPUT_MODULE2_BUSY,
    CORE_INPUT_MODULE2_ERROR,

    CORE_INPUT_CONSOLE_TEST
} core_input_type_t;

/**
 * CORE 输入事件结构体
 */
typedef struct {
    core_input_type_t type;
    m1_event_t m1_event;
    char text[256];
    uint8_t confidence;
    uint32_t timestamp_ms;
} core_input_t;

#ifdef __cplusplus
}
#endif

#endif /* XIAOA_CORE_TYPES_H */

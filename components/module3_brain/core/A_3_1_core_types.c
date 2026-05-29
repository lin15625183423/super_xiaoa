/**
 * A_3_1: 枚举值转名称字符串
 * 【不需改动 - 已完成】
 */
#include "xiaoa_core_internal.h"
#include "esp_log.h"

static const char *TAG = "A_3_1";

const char *xiaoa_func_to_name(xiaoa_func_t func)
{
    switch (func) {
        case FUNC_NONE:            return "NONE";
        case FUNC_A1:              return "A1";
        case FUNC_A2:              return "A2";
        case FUNC_B1:              return "B1";
        case FUNC_B2:              return "B2";
        case FUNC_B3:              return "B3";
        case FUNC_B4_20:           return "B4_20";
        case FUNC_B4_40:           return "B4_40";
        case FUNC_B4_60:           return "B4_60";
        case FUNC_C1_GOOD:         return "C1_GOOD";
        case FUNC_C1_BAD:          return "C1_BAD";
        case FUNC_C1_HOT:          return "C1_HOT";
        case FUNC_C1_DRY:          return "C1_DRY";
        case FUNC_D1:              return "D1";
        case FUNC_D2:              return "D2";
        case FUNC_E1:              return "E1";
        case FUNC_E2_THINKING:     return "E2_THINKING";
        case FUNC_E2_SPEAKING:     return "E2_SPEAKING";
        case FUNC_F1:              return "F1";
        case FUNC_PERSONA_PREVIEW: return "PERSONA_PREVIEW";
        case FUNC_PERSONA_CONFIRM: return "PERSONA_CONFIRM";
        default:                   return "UNKNOWN_FUNC";
    }
}

const char *xiaoa_state_to_name(xiaoa_state_t state)
{
    switch (state) {
        case S_IDLE:        return "IDLE";
        case S_BLINK:       return "BLINK";
        case S_SLEEP:       return "SLEEP";
        case S_LOCAL_REACT: return "LOCAL_REACT";
        case S_DIZZY:       return "DIZZY";
        case S_WAKEUP:      return "WAKEUP";
        case S_LISTENING:   return "LISTENING";
        case S_THINKING:    return "THINKING";
        case S_SPEAKING:    return "SPEAKING";
        case S_ERROR:       return "ERROR";
        default:            return "UNKNOWN_STATE";
    }
}

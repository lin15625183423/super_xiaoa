#ifndef M1_PROTOCOL_H
#define M1_PROTOCOL_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * 模块1输出事件编号
 * 模块1只允许输出这些事件，不允许输出 D1/D2/E1/E2/F1 等
 */
typedef enum {
    M1_NONE = 0,

    M1_A1,          /* A1 被拿起 */
    M1_A2,          /* A2 被摇晃 */

    M1_B4_20,       /* B4 无互动20秒 */
    M1_B4_40,       /* B4 无互动40秒 */
    M1_B4_60,       /* B4 无互动60秒 */

    M1_B3,          /* B3 睡觉候选 */

    M1_C1_DATA,     /* C1 环境数据 */

    M1_BTN_SHORT,   /* Boot按键短按 */
    M1_BTN_LONG,    /* Boot按键长按 */

    M1_SENSOR_ERR   /* 传感器异常 */
} m1_event_code_t;

/**
 * 环境等级
 */
typedef enum {
    ENV_UNKNOWN = 0,
    ENV_GOOD,
    ENV_HOT,
    ENV_DRY,
    ENV_HUMID,
    ENV_BAD
} m1_env_level_t;

/**
 * 模块1输出事件结构体
 */
typedef struct {
    m1_event_code_t code;
    uint32_t timestamp_ms;
    uint8_t confidence;

    /* IMU 数据 (A_1_2) */
    float ax;
    float ay;
    float az;
    float gx;
    float gy;
    float gz;
    float acc_strength;
    float gyro_strength;

    /* 环境数据 (A_1_7) */
    float temperature;
    float humidity;
    float pressure;
    float gas_resistance;
    m1_env_level_t env_level;

    /* 无互动计时 (A_1_5) */
    uint32_t idle_time_s;
} m1_event_t;

#ifdef __cplusplus
}
#endif

#endif /* M1_PROTOCOL_H */

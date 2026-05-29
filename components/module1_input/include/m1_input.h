#ifndef M1_INPUT_H
#define M1_INPUT_H

#include <stdbool.h>
#include "m1_protocol.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * 模块1总初始化 (A_1_1)
 * 初始化IMU、环境传感器、按键、定时器等
 */
void m1_init(void);

/**
 * IMU初始化 (A_1_2)
 * 初始化BMI270，I2C通信，配置加速度/陀螺仪参数
 * @return true=成功, false=失败
 */
bool A_1_2_imu_init(void);

/**
 * 环境传感器初始化 (A_1_7)
 * 初始化BME690，I2C通信，配置温湿度/气压/气体参数
 * @return true=成功, false=失败
 */
bool A_1_7_env_init(void);

/**
 * 按键初始化 (A_1_8)
 * 初始化Boot按键GPIO，上拉输入模式
 * @return true=成功, false=失败
 */
bool A_1_8_button_init(void);

/**
 * 获取模块1事件 (A_1_1)
 * @param event      输出事件
 * @param timeout_ms 超时时间(ms)
 * @return true=获取到事件, false=超时
 */
bool m1_get_event(m1_event_t *event, uint32_t timeout_ms);

/**
 * 获取当前环境数据 (A_1_7)
 * @param temperature   温度
 * @param humidity      湿度
 * @param pressure      气压
 * @param gas_resistance 气体电阻
 * @param env_level     环境等级
 * @return true=成功, false=失败
 */
bool m1_get_env(float *temperature,
                float *humidity,
                float *pressure,
                float *gas_resistance,
                m1_env_level_t *env_level);

/**
 * 标记用户活跃，重置无互动计时 (A_1_5)
 */
void m1_mark_active(void);

#ifdef __cplusplus
}
#endif

#endif /* M1_INPUT_H */

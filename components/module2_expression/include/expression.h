#ifndef EXPRESSION_H
#define EXPRESSION_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * 模块2表达指令结构体
 * 由模块3 CORE 构造，通过 expression_apply_cmd() 发送给模块2执行
 */
typedef struct {
    const char *function_id;    /* 作品功能编号: A1/A2/B1/B2/B3/B4/C1/D1/D2/E1/E2/F1 */
    const char *func;           /* 同 function_id */

    const char *image;          /* 图片ID: P1-P10 */
    const char *image_file;     /* 图片文件名 */

    const char *light;          /* 灯光: 灯光A / 灯光B / 灯光C / 灯光D / 灯光E */

    const char *audio;          /* 音频ID: V1-V15 / NONE / AI_TTS */
    const char *audio_file;     /* 音频文件名 */

    const char *action;         /* 动作: none / fan_on / fan_off */
    const char *fan;            /* 风扇: ON / OFF / NONE */

    const char *text;           /* TTS文本 (AI_TTS时使用) */

    int duration_ms;            /* 总持续时间 */
    int hold_ms;                /* 保持时间 */

    const char *interrupt_policy; /* 中断策略 */
    int force;                  /* 强制打断标志: 0=不强制, 1=强制 */
} expression_cmd_t;

/**
 * 模块2执行结果
 */
typedef enum {
    EXPR_OK = 0,
    EXPR_BUSY_AUDIO,
    EXPR_INVALID_CMD,
    EXPR_RESOURCE_MISSING,
    EXPR_FAN_ERROR
} expression_result_t;

/**
 * 模块2初始化 (A_2_1)
 * 挂载SPIFFS、初始化LCD/灯光/音频/风扇
 */
void expression_init(void);

/**
 * SPI LCD初始化 (A_2_2)
 * 配置SPI总线、LCD面板IO、ST7789设备
 */
void A_2_2_image_init(void);

/**
 * WS2812B灯光初始化 (A_2_3)
 * 通过led_strip(SPI后端)控制，ESP32-C5无RMT
 */
void A_2_3_light_init(void);

/**
 * I2S音频初始化 (A_2_4)
 * 配置I2S1 TX通道（16bit/16kHz/单声道）
 */
void A_2_4_audio_init(void);

/**
 * 查询音频是否正在播放 (A_2_4)
 * @return true=播放中, false=空闲
 */
bool A_2_4_audio_is_playing(void);

/**
 * 强制停止当前音频播放 (A_2_4)
 * 重置I2S通道刷新缓冲区
 */
void A_2_4_audio_stop(void);

/**
 * 风扇GPIO初始化 (A_2_5)
 * 配置MOSFET控制引脚为输出模式
 */
void A_2_5_fan_init(void);

/**
 * 挂载SPIFFS资源文件系统 (A_2_6)
 * 注册VFS，校验关键资源文件
 * @return true=成功, false=失败
 */
bool A_2_6_resource_mount(void);

/**
 * 执行表达指令 (A_2_1)
 * @param cmd 表达指令
 * @return 执行结果
 */
expression_result_t expression_apply_cmd(expression_cmd_t cmd);

/**
 * 查询模块2是否忙碌 (A_2_1)
 * @return 1=忙碌, 0=空闲
 */
int expression_is_busy(void);

/**
 * 查询音频是否忙碌 (A_2_1)
 * @return 1=忙碌, 0=空闲
 */
int expression_is_audio_busy(void);

/**
 * 停止当前音频播放 (A_2_1)
 */
void expression_stop_audio(void);

/**
 * 设置显示图片 (A_2_2)
 * 只允许 P1-P10
 */
void expression_set_image(const char *image_id);

/**
 * 设置灯光 (A_2_3)
 * 只允许: 灯光A / 灯光B / 灯光C / 灯光D / 灯光E
 */
void expression_set_light(const char *light_id);

/**
 * 播放本地音频 (A_2_4)
 * 只允许: V1-V15 / NONE / AI_TTS
 */
void expression_play_audio(const char *audio_id);

/**
 * 控制风扇 (A_2_5)
 * 只允许: ON / OFF / NONE
 */
void expression_set_fan(const char *fan_cmd);

#ifdef __cplusplus
}
#endif

#endif /* EXPRESSION_H */

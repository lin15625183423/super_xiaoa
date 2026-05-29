#ifndef XIAOA_CORE_H
#define XIAOA_CORE_H

#include "xiaoa_core_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * CORE 启动入口 (A_3_2)
 * 初始化所有模块并启动主任务
 */
void xiaoa_core_start(void);

/**
 * 向 CORE 投递输入事件
 */
void xiaoa_core_post_input(const core_input_t *input);

/**
 * 语音唤醒事件 (A_3_11)
 */
void xiaoa_core_post_voice_wakeup(void);

/**
 * 语音识别文字事件 (A_3_12)
 */
void xiaoa_core_post_voice_text(const char *text, uint8_t confidence);

/**
 * 语音识别失败事件 (A_3_12)
 */
void xiaoa_core_post_voice_fail(void);

/**
 * TTS 播放完成事件 (A_3_14)
 */
void xiaoa_core_post_tts_done(void);

/**
 * TTS 播放失败事件 (A_3_14)
 */
void xiaoa_core_post_tts_fail(void);

/**
 * 模块2执行完成事件
 */
void xiaoa_core_post_module2_done(void);

/**
 * 模块2执行错误事件
 */
void xiaoa_core_post_module2_error(void);

#ifdef __cplusplus
}
#endif

#endif /* XIAOA_CORE_H */

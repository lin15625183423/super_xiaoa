#ifndef VOICE_ADAPTER_H
#define VOICE_ADAPTER_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * 语音适配器初始化 (A_3_11)
 */
void voice_adapter_init(void);

/**
 * 开始语音监听 (A_3_11)
 * 唤醒后调用此接口开始ASR识别
 */
void voice_adapter_start_listening(void);

/**
 * TTS播放接口 (A_3_14)
 * @param text 要播放的文本
 * @return true=播放启动成功, false=失败
 */
bool tts_play_text(const char *text);

#ifdef __cplusplus
}
#endif

#endif /* VOICE_ADAPTER_H */

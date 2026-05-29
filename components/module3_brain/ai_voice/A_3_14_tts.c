/**
 * A_3_14: TTS语音合成
 * 【施工中】队员E负责
 */
#include "voice_adapter.h"
#include "xiaoa_core.h"
#include "board_pins.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include <string.h>

static const char *TAG = "M3_TTS";

static void tts_done_task(void *arg)
{
    vTaskDelay(pdMS_TO_TICKS(2000));
    ESP_LOGI(TAG, "mock tts done");
    xiaoa_core_post_tts_done();
    vTaskDelete(NULL);
}

/*
 * ========== 施工标注 ==========
 * ■ 状态：MOCK（当前 vTaskDelay 2秒模拟播放，无真实语音合成）
 * ■ 负责人：队员E
 * ■ 改动范围：tts_play_text() 函数内部
 * ■ 改动步骤：
 *   1. 选择 TTS 方案：百度TTS / 讯飞TTS / Azure TTS
 *   2. 通过 HTTP POST 将文本发送到 TTS 服务端
 *   3. 接收返回的 PCM/WAV 音频流
 *   4. 通过 I2S (复用 A_2_4 的音频通道) 播放音频
 *   5. 播放完成后调用 xiaoa_core_post_tts_done()
 *   6. 如果网络/服务异常，调用 xiaoa_core_post_tts_fail()
 * ■ 接口约束（禁止修改）：
 *   - 函数签名: void tts_play_text(const char *text)
 *   - 播放完成回调: xiaoa_core_post_tts_done()
 *   - 播放失败回调: xiaoa_core_post_tts_fail()
 *   - 音频格式: 16kHz, 16-bit, 单声道（与系统I2S配置一致）
 * ■ 硬件接线：
 *   - 输出: 复用 A_2_4 的 I2S PDM TX 通道
 *   - 注意: 需与 expression_play_audio() 互斥，不可同时播放
 * ■ 测试方法：
 *   - 串口输入 "E2 你好" → AI回复后应听到 TTS 语音播报
 *   - 播报完成后串口应出现 "TTS_DONE" 相关日志
 *   - 如果WiFi未连接，应走 fallback(F1)
 * ■ 可选方案对比：
 *   - 百度TTS: 中文效果好，需申请API Key，免费额度有限
 *   - 讯飞TTS: 中文最佳，SDK较重
 *   - Azure TTS: 多语言，质量高，需Azure账号
 * =============================
 */
bool tts_play_text(const char *text)
{
    if (!text || strlen(text) == 0) {
        ESP_LOGW(TAG, "TTS empty text");
        return false;
    }

    ESP_LOGI(TAG, "mock play: \"%s\"", text);

    /* TODO: 实装时替换为真实TTS流程:
     *   1. gpio_set_level(BOARD_PA_ENABLE, 1);   // 开PA
     *   2. expression_stop_audio();               // 停本地音频，释放I2S0
     *   3. 调TTS API/本地合成 → I2S PDM TX输出
     *   4. 播放完毕: gpio_set_level(BOARD_PA_ENABLE, 0);  // 关PA
     *   5. xiaoa_core_post_tts_done();
     */

    TaskHandle_t handle = NULL;
    BaseType_t ret = xTaskCreate(tts_done_task, "tts_done", 2048, NULL, 5, &handle);
    if (ret != pdPASS || handle == NULL) {
        ESP_LOGE(TAG, "Failed to create tts_done task");
        xiaoa_core_post_tts_fail();
        return false;
    }

    return true;
}

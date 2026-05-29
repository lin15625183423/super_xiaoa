/**
 * A_3_11: 语音唤醒
 * 【施工中】队员E负责
 */
#include "voice_adapter.h"
#include "board_pins.h"
#include "esp_log.h"

static const char *TAG = "M3_VOICE";

void voice_adapter_init(void)
{
    ESP_LOGI(TAG, "init mock ok");
}

/*
 * ========== 施工标注 ==========
 * ■ 状态：MOCK（当前无真实唤醒检测，仅框架）
 * ■ 负责人：队员E
 * ■ 改动范围：voice_wakeup_task() 中的唤醒检测逻辑
 * ■ 改动步骤：
 *   1. 选择唤醒方案：esp-sr(本地离线) 或 云端VAD
 *   2. 配置麦克风 ADC 采集（ADC1_CH4, GPIO4, 16kHz采样）
 *   3. 将音频帧送入唤醒引擎检测
 *   4. 检测到唤醒词时调用 xiaoa_core_post_voice_wakeup()
 *   5. （可选）唤醒后启动 ASR 识别流程
 * ■ 接口约束（禁止修改）：
 *   - 唤醒回调: xiaoa_core_post_voice_wakeup() — 通知CORE进入唤醒状态
 *   - ASR结果: xiaoa_core_post_voice_text(text, confidence) — 识别到文字
 *   - ASR失败: xiaoa_core_post_voice_fail() — 识别超时或失败
 *   - 适配层: voice_adapter_start_listening() — CORE调用，通知开始收听
 * ■ 硬件接线：
 *   - 麦克风: ADC1_CH4 (GPIO4), 模拟输入, 16kHz采样
 *   - 接线: 开发板板载麦克风（无需额外接线）
 * ■ 测试方法：
 *   - 说出唤醒词 → 串口应出现 "VOICE_WAKEUP"
 *   - 设备应播放 E1 唤醒音(aud_wakeup.wav) + 显示 img_ai.png
 *   - 串口输入 "E1" 可绕过唤醒直接测试后续流程
 * ■ 可选方案对比：
 *   - esp-sr: 本地离线，延迟低，占用CPU/RAM较多
 *   - 云端VAD: 需WiFi，延迟高，但准确率高
 * =============================
 */
void voice_adapter_start_listening(void)
{
    ESP_LOGI(TAG, "start listening mock");
    /* 不自动投递文字，文字由 console 的 VOICE_ENV / E2 xxx 模拟 */
}

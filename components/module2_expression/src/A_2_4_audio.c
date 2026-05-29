/**
 * A_2_4: I2S音频播放
 * 【施工中】队员D负责
 */
#include "expression.h"
#include "board_pins.h"
#include "driver/i2s_pdm.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "esp_rom_gpio.h"
#include "soc/gpio_sig_map.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <string.h>
#include <stdio.h>

static const char *TAG = "M2_AUDIO";

#define WAV_READ_BUF_SIZE  1024
#define AUDIO_TASK_STACK   4096
#define AUDIO_TASK_PRIO    6

typedef struct {
    const char *id;
    const char *file;
    int duration_ms;
} audio_entry_t;

static const audio_entry_t audio_map[] = {
    {"V1",  "aud_hug.wav",         2000},
    {"V2",  "aud_dizzy.wav",       2000},
    {"V3",  "aud_wait_20.wav",     2500},
    {"V4",  "aud_wait_40.wav",     2500},
    {"V5",  "aud_wait_60.wav",     2500},
    {"V6",  "aud_env_good.wav",    2500},
    {"V7",  "aud_env_bad.wav",     2500},
    {"V8",  "aud_env_hot.wav",     2500},
    {"V9",  "aud_env_dry.wav",     2500},
    {"V10", "aud_fan_on.wav",      2000},
    {"V11", "aud_fan_off.wav",     2000},
    {"V12", "aud_wakeup.wav",      2000},
    {"V13", "aud_thinking.wav",    2500},
    {"V14", "aud_error.wav",       2000},
    {"V15", "aud_persona_done.wav",2000},
    {NULL,  NULL,                  0}
};

static i2s_chan_handle_t s_tx_handle = NULL;
static volatile bool s_audio_playing = false;
static char s_current_file[64] = {0};

/* 播放任务：在独立任务中读取WAV文件并写入I2S PDM TX */
static void audio_play_task(void *arg)
{
    char filepath[80];
    snprintf(filepath, sizeof(filepath), "/spiffs/%s", s_current_file);

    FILE *f = fopen(filepath, "rb");
    if (!f) {
        ESP_LOGE(TAG, "cannot open %s", filepath);
        s_audio_playing = false;
        vTaskDelete(NULL);
        return;
    }

    /* 跳过WAV头（标准WAV头44字节） */
    uint8_t header[44];
    if (fread(header, 1, 44, f) != 44) {
        ESP_LOGE(TAG, "read WAV header failed");
        fclose(f);
        s_audio_playing = false;
        vTaskDelete(NULL);
        return;
    }

    /* 循环读取PCM数据写入I2S */
    uint8_t *buf = malloc(WAV_READ_BUF_SIZE);
    if (!buf) {
        ESP_LOGE(TAG, "malloc failed");
        fclose(f);
        s_audio_playing = false;
        vTaskDelete(NULL);
        return;
    }

    /* PA使能 - 开始播放 */
    gpio_set_level(BOARD_PA_ENABLE, 1);

    s_audio_playing = true;
    size_t bytes_read;
    while (s_audio_playing && (bytes_read = fread(buf, 1, WAV_READ_BUF_SIZE, f)) > 0) {
        size_t bytes_written = 0;
        esp_err_t ret = i2s_channel_write(s_tx_handle, buf, bytes_read, &bytes_written, portMAX_DELAY);
        if (ret != ESP_OK) {
            ESP_LOGW(TAG, "i2s write err: %s", esp_err_to_name(ret));
            break;
        }
    }

    /* PA关闭 - 播放结束 */
    gpio_set_level(BOARD_PA_ENABLE, 0);

    free(buf);
    fclose(f);
    s_audio_playing = false;
    ESP_LOGI(TAG, "play done: %s", s_current_file);
    vTaskDelete(NULL);
}

void A_2_4_audio_init(void)
{
    /* PA功放初始化 - 默认关闭省电 */
    gpio_config_t pa_conf = {
        .pin_bit_mask = (1ULL << BOARD_PA_ENABLE),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
    };
    gpio_config(&pa_conf);
    gpio_set_level(BOARD_PA_ENABLE, 0);  /* PA默认关闭 */

    /* I2S PDM TX 通道配置 */
    i2s_chan_config_t chan_cfg = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_0, I2S_ROLE_MASTER);
    chan_cfg.auto_clear = true;
    esp_err_t ret = i2s_new_channel(&chan_cfg, &s_tx_handle, NULL);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "i2s new channel failed: %s", esp_err_to_name(ret));
        return;
    }

    /* PDM TX 模式配置 */
    i2s_pdm_tx_config_t pdm_cfg = {
        .clk_cfg = I2S_PDM_TX_CLK_DEFAULT_CONFIG(BOARD_AUDIO_SAMPLE_RATE),
        .slot_cfg = I2S_PDM_TX_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_MONO),
        .gpio_cfg = {
            .clk = GPIO_NUM_NC,          /* PDM模式不需要外部CLK */
            .dout = BOARD_SPK_PDM_DOUT,  /* GPIO11 正相输出 */
            .invert_flags = { .clk_inv = false },
        },
    };
    /* 优化PDM参数 */
    pdm_cfg.clk_cfg.up_sample_fs = 480;
    pdm_cfg.slot_cfg.sd_scale = I2S_PDM_SIG_SCALING_MUL_4;
    pdm_cfg.slot_cfg.hp_scale = I2S_PDM_SIG_SCALING_MUL_4;
    pdm_cfg.slot_cfg.lp_scale = I2S_PDM_SIG_SCALING_MUL_4;
    pdm_cfg.slot_cfg.sinc_scale = I2S_PDM_SIG_SCALING_MUL_4;

    ret = i2s_channel_init_pdm_tx_mode(s_tx_handle, &pdm_cfg);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "i2s init pdm tx mode failed: %s", esp_err_to_name(ret));
        i2s_del_channel(s_tx_handle);
        s_tx_handle = NULL;
        return;
    }

    ret = i2s_channel_enable(s_tx_handle);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "i2s enable failed: %s", esp_err_to_name(ret));
        i2s_del_channel(s_tx_handle);
        s_tx_handle = NULL;
        return;
    }

    /* 配置PDM反相输出到GPIO10 (推挽驱动扬声器) */
    gpio_set_direction(BOARD_SPK_PDM_DOUT_N, GPIO_MODE_OUTPUT);
    esp_rom_gpio_connect_out_signal(BOARD_SPK_PDM_DOUT_N, I2SO_SD_OUT_IDX, true, false);

    ESP_LOGI(TAG, "init ok, PDM TX DOUT=%d DOUT_N=%d PA=%d %dHz",
             BOARD_SPK_PDM_DOUT, BOARD_SPK_PDM_DOUT_N,
             BOARD_PA_ENABLE, BOARD_AUDIO_SAMPLE_RATE);
}

bool A_2_4_audio_is_playing(void)
{
    return s_audio_playing;
}

void A_2_4_audio_stop(void)
{
    if (s_audio_playing) {
        s_audio_playing = false;
        /* 重置I2S TX以刷新缓冲区，让旧任务尽快退出 */
        if (s_tx_handle) {
            i2s_channel_disable(s_tx_handle);
            i2s_channel_enable(s_tx_handle);
        }
    }
    gpio_set_level(BOARD_PA_ENABLE, 0);  /* 确保PA关闭 */
}

/*
 * ========== 施工标注 ==========
 * ■ 状态：框架完成（I2S PDM TX 初始化已完成，WAV播放逻辑已实现）
 * ■ 负责人：队员D
 * ■ 改动范围：验证音质，调整 PDM 参数（如需要）
 * ■ 改动步骤：
 *   1. 接好扬声器，烧录后测试音频是否正常播放
 *   2. 如有杂音/音量问题，调整 I2S PDM 的 up_sample 参数
 *   3. 如有爆音，检查 WAV 文件格式是否为 16kHz/16bit/单声道
 *   4. 确认 expression_stop_audio() 能正常打断播放
 * ■ 接口约束（禁止修改）：
 *   - 播放函数: void expression_play_audio(const char *audio_id)
 *   - audio_id 取值: "V1"~"V15" / "NONE"（NONE=不播放）
 *   - 文件路径: /spiffs/aud_hug.wav, /spiffs/aud_dizzy.wav 等
 *   - 停止函数: void expression_stop_audio() — 强制打断当前播放
 *   - 忙检测: int expression_is_audio_busy() — 返回1=播放中
 * ■ 硬件接线：
 *   - 输出: I2S PDM TX, PDM+=GPIO11(DOUT), PDM-=GPIO10
 *   - 功放使能: GPIO1 (HIGH=通电，已在init中开启)
 *   - 扬声器: 插入开发板 Speaker 接口
 *   - WAV格式: 16kHz, 16-bit, 单声道
 * ■ 测试方法：
 *   - 串口输入 "A1" → 应听到 aud_hug.wav 播放（约2秒）
 *   - 串口输入 "A2" → 应听到 aud_dizzy.wav 播放
 *   - 播放中输入 "D1"(force=1) → 应打断当前音频，播放 aud_fan_on.wav
 *   - 如果无声，检查：1)扬声器接线 2)GPIO1功放使能 3)WAV文件在SPIFFS中
 * =============================
 */
void expression_play_audio(const char *audio_id)
{
    if (!audio_id) return;
    if (!s_tx_handle) {
        ESP_LOGW(TAG, "audio skip, I2S not initialized");
        return;
    }

    if (strcmp(audio_id, "NONE") == 0) return;
    if (strcmp(audio_id, "AI_TTS") == 0) return;   /* AI_TTS由模块3处理 */

    /* 查文件名 */
    const char *file = NULL;
    for (int i = 0; audio_map[i].id != NULL; i++) {
        if (strcmp(audio_id, audio_map[i].id) == 0) {
            file = audio_map[i].file;
            break;
        }
    }
    if (!file) {
        ESP_LOGW(TAG, "unknown audio: %s", audio_id);
        return;
    }

    /* 如果正在播放，先停掉 */
    if (s_audio_playing) {
        ESP_LOGI(TAG, "stopping current playback");
        A_2_4_audio_stop();
        vTaskDelay(pdMS_TO_TICKS(80));   /* 等旧任务退出 */
    }

    /* 保存文件名，启动播放任务 */
    strncpy(s_current_file, file, sizeof(s_current_file) - 1);
    ESP_LOGI(TAG, "play %s -> %s", audio_id, file);

    xTaskCreate(audio_play_task, "audio_play", AUDIO_TASK_STACK, NULL, AUDIO_TASK_PRIO, NULL);
}

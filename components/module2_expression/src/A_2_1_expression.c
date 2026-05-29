/**
 * A_2_1: 表达指令引擎
 * 【已完成，不需改动】
 */
#include "expression.h"
#include "board_pins.h"
#include "esp_log.h"
#include <string.h>
#include <stdio.h>

static const char *TAG = "M2";

static bool s_expr_inited = false;
static char s_current_image[16] = "";
static char s_current_light[32] = "";
static char s_current_audio[16] = "";

/* 子模块init函数，在各A_2_x文件中实现 */
extern void A_2_2_image_init(void);
extern void A_2_3_light_init(void);
extern void A_2_4_audio_init(void);
extern void A_2_5_fan_init(void);
extern bool A_2_6_resource_mount(void);
extern void A_2_6_shell_resource_check(void);
extern bool A_2_4_audio_is_playing(void);
extern void A_2_4_audio_stop(void);

void expression_init(void)
{
    ESP_LOGI(TAG, "init start");

    /* 先挂载资源文件系统 */
    ESP_LOGI(TAG, "step 1/5: SPIFFS mount");
    A_2_6_resource_mount();
    A_2_6_shell_resource_check();

    /* 初始化各子模块 */
    ESP_LOGI(TAG, "step 2/5: LCD image");
    A_2_2_image_init();
    ESP_LOGI(TAG, "step 3/5: light");
    A_2_3_light_init();
    ESP_LOGI(TAG, "step 4/5: audio I2S");
    A_2_4_audio_init();
    ESP_LOGI(TAG, "step 5/5: fan");
    A_2_5_fan_init();

    s_expr_inited = true;
    s_current_image[0] = '\0';
    s_current_light[0] = '\0';
    s_current_audio[0] = '\0';
    ESP_LOGI(TAG, "init success");
}

static bool is_valid_image(const char *id)
{
    if (!id || id[0] == '\0') return true;
    for (int i = 1; i <= 10; i++) {
        char buf[4];
        snprintf(buf, sizeof(buf), "P%d", i);
        if (strcmp(id, buf) == 0) return true;
    }
    return false;
}

static bool is_valid_light(const char *id)
{
    if (!id || id[0] == '\0') return true;
    if (strcmp(id, "灯光A") == 0) return true;
    if (strcmp(id, "灯光B") == 0) return true;
    if (strcmp(id, "灯光C") == 0) return true;
    if (strcmp(id, "灯光D") == 0) return true;
    if (strcmp(id, "灯光E") == 0) return true;
    return false;
}

static bool is_valid_audio(const char *id)
{
    if (!id || id[0] == '\0') return true;
    if (strcmp(id, "NONE") == 0) return true;
    if (strcmp(id, "AI_TTS") == 0) return true;
    for (int i = 1; i <= 15; i++) {
        char buf[4];
        snprintf(buf, sizeof(buf), "V%d", i);
        if (strcmp(id, buf) == 0) return true;
    }
    return false;
}

static bool is_valid_fan(const char *id)
{
    if (!id || id[0] == '\0') return true;
    if (strcmp(id, "ON") == 0) return true;
    if (strcmp(id, "OFF") == 0) return true;
    if (strcmp(id, "NONE") == 0) return true;
    return false;
}

static bool is_valid_action(const char *id)
{
    if (!id || id[0] == '\0') return true;
    if (strcmp(id, "none") == 0) return true;
    if (strcmp(id, "fan_on") == 0) return true;
    if (strcmp(id, "fan_off") == 0) return true;
    return false;
}

expression_result_t expression_apply_cmd(expression_cmd_t cmd)
{
    if (!s_expr_inited) return EXPR_INVALID_CMD;
    if (!cmd.function_id || !cmd.func) return EXPR_INVALID_CMD;
    if (!is_valid_image(cmd.image)) return EXPR_RESOURCE_MISSING;
    if (!is_valid_light(cmd.light)) return EXPR_INVALID_CMD;
    if (!is_valid_audio(cmd.audio)) return EXPR_INVALID_CMD;
    if (!is_valid_fan(cmd.fan)) return EXPR_INVALID_CMD;
    if (!is_valid_action(cmd.action)) return EXPR_INVALID_CMD;

    bool audio_busy = expression_is_audio_busy();

    /* 先处理风扇 */
    if (cmd.fan && strcmp(cmd.fan, "NONE") != 0) {
        expression_set_fan(cmd.fan);
    }

    /* 显示图片 */
    if (cmd.image) {
        expression_set_image(cmd.image);
    }

    /* 切灯光 */
    if (cmd.light) {
        expression_set_light(cmd.light);
    }

    /* 处理音频 */
    if (cmd.audio && strcmp(cmd.audio, "NONE") != 0) {
        if (strcmp(cmd.audio, "AI_TTS") == 0) {
            ESP_LOGI(TAG, "_AUDIO] AI_TTS reserved for module3 TTS");
            return EXPR_OK;
        }
        if (audio_busy) {
            if (cmd.force) {
                expression_stop_audio();
                expression_play_audio(cmd.audio);
            } else {
                ESP_LOGI(TAG, "_AUDIO] busy, skip audio (force=0)");
                return EXPR_BUSY_AUDIO;
            }
        } else {
            expression_play_audio(cmd.audio);
        }
    }

    return EXPR_OK;
}

int expression_is_busy(void)
{
    return expression_is_audio_busy();
}

int expression_is_audio_busy(void)
{
    return A_2_4_audio_is_playing() ? 1 : 0;
}

void expression_stop_audio(void)
{
    ESP_LOGI(TAG, "_AUDIO] stop current audio");
    A_2_4_audio_stop();
}

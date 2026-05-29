/**
 * A_3_15: 人格ID持久化与prompt
 * 【不需改动 - 已完成】
 */
#include "personality.h"
#include "esp_log.h"
#include "nvs_flash.h"
#include "nvs.h"

static const char *TAG = "M3_PERSONA";

#define NVS_NAMESPACE "xiaoa"
#define NVS_KEY       "persona_id"

static int s_personality_id = 1;

static const char *s_persona_prompts[] = {
    NULL,
    "你是桌面AI宠物小A，说话活泼简短（不超过30字），积极乐观，适合语音播放，不要用markdown格式。",
    "你是桌面AI宠物小A，说话温柔简短（不超过30字），关心用户，适合语音播放，不要用markdown格式。",
    "你是桌面AI宠物小A，说话冷静简短（不超过30字），有条理，适合语音播放，不要用markdown格式。",
    "你是桌面AI宠物小A，说话有点傲娇但简短（不超过30字），不攻击用户，适合语音播放，不要用markdown格式。",
    "你是桌面AI宠物小A，擅长陪用户学习，回答简短（不超过30字），鼓励用户，适合语音播放，不要用markdown格式。"
};

static const char *s_persona_names[] = {
    NULL,
    "元气活泼型",
    "温柔贴心型",
    "冷静稳重型",
    "傲娇毒舌型",
    "学习陪跑型"
};

int personality_load(void)
{
    nvs_handle_t handle;
    esp_err_t err = nvs_open(NVS_NAMESPACE, NVS_READONLY, &handle);
    if (err == ESP_OK) {
        int8_t val = 1;
        err = nvs_get_i8(handle, NVS_KEY, &val);
        nvs_close(handle);
        if (err == ESP_OK && val >= 1 && val <= 5) {
            s_personality_id = val;
        }
    }
    ESP_LOGI(TAG, "load id=%d (%s)", s_personality_id, s_persona_names[s_personality_id]);
    return s_personality_id;
}

void personality_save(int personality_id)
{
    if (personality_id < 1 || personality_id > 5) {
        ESP_LOGW(TAG, "invalid id=%d", personality_id);
        return;
    }
    s_personality_id = personality_id;

    nvs_handle_t handle;
    esp_err_t err = nvs_open(NVS_NAMESPACE, NVS_READWRITE, &handle);
    if (err == ESP_OK) {
        nvs_set_i8(handle, NVS_KEY, (int8_t)personality_id);
        nvs_commit(handle);
        nvs_close(handle);
    } else {
        ESP_LOGW(TAG, "NVS write failed, using static only");
    }
    ESP_LOGI(TAG, "save id=%d (%s)", personality_id, s_persona_names[personality_id]);
}

const char *personality_get_prompt(int personality_id)
{
    if (personality_id < 1 || personality_id > 5) return s_persona_prompts[1];
    return s_persona_prompts[personality_id];
}

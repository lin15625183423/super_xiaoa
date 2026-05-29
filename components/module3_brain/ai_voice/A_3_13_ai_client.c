/**
 * A_3_13: AI大模型客户端
 * 【施工中】队员F负责
 */
#include "ai_client.h"
#include "xiaoa_core_internal.h"
#include "personality.h"
#include "esp_http_client.h"
#include "esp_log.h"
#include "cJSON.h"
#include <string.h>

static const char *TAG = "M3_AI";

/* ===== API配置，按实际修改 ===== */
#define AI_API_URL      "https://api.deepseek.com/v1/chat/completions"
#define AI_API_KEY      "YOUR_API_KEY_HERE"     /* 换成你的Key，或从Kconfig读 */
#define AI_API_MODEL    "deepseek-chat"
#define AI_MAX_REPLY    256                      /* 回复最大字符数，适合语音播 */
#define AI_HTTP_STACK   8192

static volatile bool s_ai_running = false;
static volatile bool s_done = false;
static volatile bool s_failed = false;
static char s_reply[512] = {0};

/* HTTP响应累积缓冲 */
static char s_resp_buf[2048] = {0};
static int s_resp_len = 0;

static esp_err_t http_event_handler(esp_http_client_event_t *evt)
{
    switch (evt->event_id) {
    case HTTP_EVENT_ON_DATA:
        if (s_resp_len + evt->data_len < (int)sizeof(s_resp_buf) - 1) {
            memcpy(s_resp_buf + s_resp_len, evt->data, evt->data_len);
            s_resp_len += evt->data_len;
            s_resp_buf[s_resp_len] = '\0';
        }
        break;
    default:
        break;
    }
    return ESP_OK;
}

/* HTTP请求任务：在独立任务中执行，不阻塞core_main_task */
static void ai_http_task(void *arg)
{
    char *question = (char *)arg;
    /* 安全读取 personality_id（用memcpy避免对齐问题） */
    int personality_id;
    memcpy(&personality_id, question + strlen(question) + 1, sizeof(int));

    /* 构造JSON请求体 */
    cJSON *root = cJSON_CreateObject();
    cJSON_AddStringToObject(root, "model", AI_API_MODEL);
    cJSON *msgs = cJSON_AddArrayToObject(root, "messages");

    /* system prompt */
    cJSON *sys_msg = cJSON_CreateObject();
    cJSON_AddStringToObject(sys_msg, "role", "system");
    cJSON_AddStringToObject(sys_msg, "content", personality_get_prompt(personality_id));
    cJSON_AddItemToArray(msgs, sys_msg);

    /* user question */
    cJSON *usr_msg = cJSON_CreateObject();
    cJSON_AddStringToObject(usr_msg, "role", "user");
    cJSON_AddStringToObject(usr_msg, "content", question);
    cJSON_AddItemToArray(msgs, usr_msg);

    char *post_data = cJSON_PrintUnformatted(root);
    cJSON_Delete(root);

    if (!post_data) {
        ESP_LOGE(TAG, "JSON create failed");
        s_failed = true;
        free(question);
        vTaskDelete(NULL);
        return;
    }

    ESP_LOGI(TAG, "HTTP POST to %s", AI_API_URL);

    /* 清空响应缓冲 */
    s_resp_len = 0;
    memset(s_resp_buf, 0, sizeof(s_resp_buf));

    /* 配置HTTP客户端 */
    esp_http_client_config_t http_cfg = {
        .url = AI_API_URL,
        .method = HTTP_METHOD_POST,
        .event_handler = http_event_handler,
        .timeout_ms = 20000,
        .buffer_size = 2048,
    };
    esp_http_client_handle_t client = esp_http_client_init(&http_cfg);

    /* 设置请求头 */
    esp_http_client_set_header(client, "Content-Type", "application/json");
    char auth_header[128];
    snprintf(auth_header, sizeof(auth_header), "Bearer %s", AI_API_KEY);
    esp_http_client_set_header(client, "Authorization", auth_header);

    /* 设置POST数据 */
    esp_http_client_set_post_field(client, post_data, strlen(post_data));

    /* 执行请求 */
    esp_err_t err = esp_http_client_perform(client);
    int status_code = esp_http_client_get_status_code(client);

    if (err == ESP_OK && status_code == 200) {
        /* 解析JSON响应，提取回复文本 */
        cJSON *resp = cJSON_Parse(s_resp_buf);
        if (resp) {
            cJSON *choices = cJSON_GetObjectItem(resp, "choices");
            if (choices && cJSON_GetArraySize(choices) > 0) {
                cJSON *first = cJSON_GetArrayItem(choices, 0);
                cJSON *message = cJSON_GetObjectItem(first, "message");
                cJSON *content = cJSON_GetObjectItem(message, "content");
                if (content && cJSON_IsString(content)) {
                    const char *text = content->valuestring;
                    /* 截断过长回复 */
                    int len = strlen(text);
                    if (len > AI_MAX_REPLY) len = AI_MAX_REPLY;
                    strncpy(s_reply, text, len);
                    s_reply[len] = '\0';
                    s_done = true;
                    ESP_LOGI(TAG, "AI reply: \"%s\"", s_reply);
                }
            }
            cJSON_Delete(resp);
        }
        if (!s_done) {
            ESP_LOGE(TAG, "JSON parse failed, raw: %.200s", s_resp_buf);
            s_failed = true;
        }
    } else {
        ESP_LOGE(TAG, "HTTP failed: err=%s status=%d", esp_err_to_name(err), status_code);
        s_failed = true;
    }

    esp_http_client_cleanup(client);
    free(post_data);
    free(question);

    vTaskDelete(NULL);
}

void ai_client_init(void)
{
    s_ai_running = false;
    s_done = false;
    s_failed = false;
    ESP_LOGI(TAG, "init ok (HTTP mode, url=%s)", AI_API_URL);
}

/*
 * ========== 施工标注 ==========
 * ■ 状态：半实装（HTTP请求框架完整，需配置真实API Key）
 * ■ 负责人：队员F
 * ■ 改动范围：API Key 配置 + 网络连通验证
 * ■ 改动步骤：
 *   1. 在 Kconfig 或代码中填入真实的 DeepSeek API Key
 *   2. 确保 WiFi 已通过 menuconfig 正确配置（SSID + Password）
 *   3. 烧录后验证 WiFi 连接成功（串口出现 IP 地址）
 *   4. 测试 AI 请求是否能正常收到回复
 *   5. （可选）调整 personality prompt 内容
 * ■ 接口约束（禁止修改）：
 *   - 启动函数: void ai_client_start(const char *text, int personality_id)
 *   - 轮询函数: ai_poll_result_t ai_client_poll(char *buf, size_t len)
 *   - 返回值: AI_POLL_WAITING / AI_POLL_DONE / AI_POLL_ERROR
 *   - HTTP端点: https://api.deepseek.com/chat/completions（已配置）
 *   - 超时: 25秒（AI_TIMEOUT_MS，已定义）
 * ■ 配置方法：
 *   - WiFi: idf.py menuconfig → XiaoA Configuration → WiFi SSID/Password
 *   - API Key: 在本文件顶部 #define DEEPSEEK_API_KEY 处填入
 *   - 或通过 Kconfig 注入（更安全）
 * ■ 测试方法：
 *   - 串口输入 "E2 你好" → 应在5-15秒内串口出现 AI 回复文本
 *   - 如果出现 "AI_TIMEOUT" → 检查WiFi连接和API Key
 *   - 如果出现 "HTTP error" → 检查网络是否能访问 api.deepseek.com
 *   - 串口输入 "E2 现在几点" → 验证多轮对话
 * =============================
 */
bool ai_client_start(const char *question, int personality_id)
{
    if (!question || strlen(question) == 0) return false;

    /* 分配一块内存存 question + personality_id，传给HTTP任务 */
    int q_len = strlen(question);
    char *arg_buf = malloc(q_len + 1 + sizeof(int));
    if (!arg_buf) return false;
    strcpy(arg_buf, question);
    /* 安全写入 personality_id（用memcpy避免对齐问题） */
    memcpy(arg_buf + q_len + 1, &personality_id, sizeof(int));

    s_ai_running = true;
    s_done = false;
    s_failed = false;
    memset(s_reply, 0, sizeof(s_reply));

    BaseType_t ret = xTaskCreate(ai_http_task, "ai_http", AI_HTTP_STACK, arg_buf, 5, NULL);
    if (ret != pdPASS) {
        ESP_LOGE(TAG, "create ai_http task failed");
        s_ai_running = false;
        free(arg_buf);
        return false;
    }

    ESP_LOGI(TAG, "start question=\"%s\" personality_id=%d", question, personality_id);
    return true;
}

bool ai_client_poll(char *reply, int reply_size, bool *done, bool *failed)
{
    if (!s_ai_running) {
        if (done) *done = false;
        if (failed) *failed = false;
        return true;
    }

    if (s_failed) {
        if (failed) *failed = true;
        if (done) *done = false;
        s_ai_running = false;
        return true;
    }

    if (s_done) {
        if (reply && reply_size > 0) {
            strncpy(reply, s_reply, reply_size - 1);
            reply[reply_size - 1] = '\0';
        }
        if (done) *done = true;
        if (failed) *failed = false;
        s_ai_running = false;
        return true;
    }

    /* 还在请求中 */
    if (done) *done = false;
    if (failed) *failed = false;
    return true;
}

/**
 * A_3_2: 系统启动入口，创建所有任务和队列
 *
 * WiFi配置方法: idf.py menuconfig → XiaoA Configuration → WiFi SSID/Password
 * 如果FreeRTOS tick不是1ms，core_now_ms() 改用esp_timer_get_time()/1000
 */
#include "xiaoa_core_internal.h"
#include "m1_input.h"
#include "expression.h"
#include "ai_client.h"
#include "voice_adapter.h"
#include "personality.h"
#include "nvs_flash.h"
#include "esp_wifi.h"
#include "esp_netif.h"
#include "esp_event.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "esp_log.h"
#include <string.h>

static const char *TAG = "A_3_2";

#define CORE_QUEUE_LEN 16

static QueueHandle_t s_core_queue = NULL;

/* ===== WiFi配置 - 通过menuconfig设置 =====
 * idf.py menuconfig → XiaoA Configuration → WiFi SSID/Password
 * WiFi不连，AI对话用不了（其他功能不影响：A1/A2/B3/B4/C1/D1/D2完全本地）
 * WiFi连接是异步的，不会等连上才初始化后续模块，连不上AI走F1兜底
 */
#define WIFI_SSID       CONFIG_XIAOA_WIFI_SSID
#define WIFI_PASSWORD   CONFIG_XIAOA_WIFI_PASSWORD
#define MAX_RETRY       5

static int s_wifi_retry = 0;

static void wifi_event_handler(void *arg, esp_event_base_t base,
                                int32_t id, void *data)
{
    if (base == WIFI_EVENT && id == WIFI_EVENT_STA_START) {
        esp_wifi_connect();
    } else if (base == WIFI_EVENT && id == WIFI_EVENT_STA_DISCONNECTED) {
        if (s_wifi_retry < MAX_RETRY) {
            esp_wifi_connect();
            s_wifi_retry++;
            ESP_LOGW(TAG, "WiFi retry %d/%d", s_wifi_retry, MAX_RETRY);
        } else {
            ESP_LOGE(TAG, "WiFi failed after %d retries, AI won't work", MAX_RETRY);
        }
    } else if (base == IP_EVENT && id == IP_EVENT_STA_GOT_IP) {
        ip_event_got_ip_t *event = (ip_event_got_ip_t *)data;
        ESP_LOGI(TAG, "WiFi connected, IP: " IPSTR, IP2STR(&event->ip_info.ip));
        s_wifi_retry = 0;
    }
}

static void wifi_init_sta(void)
{
    esp_netif_init();
    esp_event_loop_create_default();
    esp_netif_create_default_wifi_sta();

    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    esp_wifi_init(&cfg);

    esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, &wifi_event_handler, NULL);
    esp_event_handler_register(IP_EVENT, IP_EVENT_STA_GOT_IP, &wifi_event_handler, NULL);

    wifi_config_t wifi_config = {
        .sta = {
            .ssid = WIFI_SSID,
            .password = WIFI_PASSWORD,
            .threshold.authmode = WIFI_AUTH_WPA2_PSK,
        },
    };
    esp_wifi_set_mode(WIFI_MODE_STA);
    esp_wifi_set_config(WIFI_IF_STA, &wifi_config);
    esp_wifi_start();
    ESP_LOGI(TAG, "WiFi connecting to SSID: %s ...", WIFI_SSID);
}

/* 全局 context 定义 */
xiaoa_core_ctx_t g_ctx = {0};

int64_t core_now_ms(void)
{
    return (int64_t)(xTaskGetTickCount() * portTICK_PERIOD_MS);
}

static void m1_poll_task(void *arg)
{
    m1_event_t m1_evt;
    for (;;) {
        if (m1_get_event(&m1_evt, 100)) {
            core_input_t input = {0};
            input.type = CORE_INPUT_M1_EVENT;
            input.m1_event = m1_evt;
            input.timestamp_ms = (uint32_t)core_now_ms();
            xiaoa_core_post_input(&input);
        }
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

static void core_main_task(void *arg)
{
    /* 初始进入 B1 待机 */
    A_3_7_dispatch_cmd(FUNC_B1, NULL);

    for (;;) {
        core_input_t input;
        if (xQueueReceive(s_core_queue, &input, pdMS_TO_TICKS(100)) == pdTRUE) {
            switch (input.type) {
            case CORE_INPUT_M1_EVENT:
                A_3_3_handle_m1_event(&input.m1_event);
                break;
            case CORE_INPUT_VOICE_WAKEUP:
                A_3_7_dispatch_cmd(FUNC_E1, NULL);
                A_3_6_enter_state(S_WAKEUP);
                break;
            case CORE_INPUT_VOICE_TEXT:
                A_3_4_handle_voice_text(input.text, input.confidence);
                break;
            case CORE_INPUT_VOICE_FAIL:
                A_3_9_fallback("VOICE_FAIL");
                break;
            case CORE_INPUT_TTS_DONE:
                A_3_8_handle_tts_done();
                break;
            case CORE_INPUT_TTS_FAIL:
                A_3_8_handle_tts_fail();
                break;
            case CORE_INPUT_MODULE2_ERROR:
                A_3_9_fallback("MODULE2_ERROR");
                break;
            default:
                break;
            }
        }
        /* 每次 tick */
        A_3_6_core_tick();
        A_3_8_poll_ai();
    }
}

void xiaoa_core_start(void)
{
    ESP_LOGI(TAG, "=== super_xiaoa CORE starting ===");

    /* 初始化 queue */
    s_core_queue = xQueueCreate(CORE_QUEUE_LEN, sizeof(core_input_t));
    if (!s_core_queue) {
        ESP_LOGE(TAG, "Failed to create core queue");
        return;
    }

    /* 初始化 context */
    memset(&g_ctx, 0, sizeof(g_ctx));
    g_ctx.state = S_IDLE;
    g_ctx.fan_is_on = false;

    /* 初始化各模块 */
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        nvs_flash_erase();
        nvs_flash_init();
    }

    g_ctx.personality_id = personality_load();

    /* WiFi连接（AI对话需要联网） */
    ESP_LOGI(TAG, "step 1/6: WiFi init");
    wifi_init_sta();

    ESP_LOGI(TAG, "step 2/6: M1 sensors");
    m1_init();
    ESP_LOGI(TAG, "step 3/6: expression");
    expression_init();
    ESP_LOGI(TAG, "step 4/6: AI client");
    ai_client_init();
    ESP_LOGI(TAG, "step 5/6: voice adapter");
    voice_adapter_init();

    /* 启动任务 */
    ESP_LOGI(TAG, "step 6/6: create tasks");
    xTaskCreate(core_main_task, "core_main", 8192, NULL, 10, NULL);
    xTaskCreate(m1_poll_task, "m1_poll", 4096, NULL, 5, NULL);
#ifdef CONFIG_XIAOA_CONSOLE_TEST
    xTaskCreate(A_3_10_console_task, "console", 4096, NULL, 3, NULL);
#endif

    ESP_LOGI(TAG, "=== CORE started ===");
}

void xiaoa_core_post_input(const core_input_t *input)
{
    if (s_core_queue && input) {
        xQueueSend(s_core_queue, input, 0);
    }
}

void xiaoa_core_post_voice_wakeup(void)
{
    core_input_t input = {0};
    input.type = CORE_INPUT_VOICE_WAKEUP;
    input.timestamp_ms = (uint32_t)core_now_ms();
    xiaoa_core_post_input(&input);
}

void xiaoa_core_post_voice_text(const char *text, uint8_t confidence)
{
    core_input_t input = {0};
    input.type = CORE_INPUT_VOICE_TEXT;
    input.confidence = confidence;
    if (text) {
        strncpy(input.text, text, sizeof(input.text) - 1);
        input.text[sizeof(input.text) - 1] = '\0';
    }
    input.timestamp_ms = (uint32_t)core_now_ms();
    xiaoa_core_post_input(&input);
}

void xiaoa_core_post_voice_fail(void)
{
    core_input_t input = {0};
    input.type = CORE_INPUT_VOICE_FAIL;
    input.timestamp_ms = (uint32_t)core_now_ms();
    xiaoa_core_post_input(&input);
}

void xiaoa_core_post_tts_done(void)
{
    core_input_t input = {0};
    input.type = CORE_INPUT_TTS_DONE;
    input.timestamp_ms = (uint32_t)core_now_ms();
    xiaoa_core_post_input(&input);
}

void xiaoa_core_post_tts_fail(void)
{
    core_input_t input = {0};
    input.type = CORE_INPUT_TTS_FAIL;
    input.timestamp_ms = (uint32_t)core_now_ms();
    xiaoa_core_post_input(&input);
}

void xiaoa_core_post_module2_done(void)
{
    core_input_t input = {0};
    input.type = CORE_INPUT_MODULE2_DONE;
    input.timestamp_ms = (uint32_t)core_now_ms();
    xiaoa_core_post_input(&input);
}

void xiaoa_core_post_module2_error(void)
{
    core_input_t input = {0};
    input.type = CORE_INPUT_MODULE2_ERROR;
    input.timestamp_ms = (uint32_t)core_now_ms();
    xiaoa_core_post_input(&input);
}

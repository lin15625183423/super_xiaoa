/**
 * A_3_10: 串口测试命令
 * 【不需改动 - 已完成】
 */
#include "xiaoa_core_internal.h"
#include "m1_input.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/usb_serial_jtag.h"
#include "esp_vfs_usb_serial_jtag.h"
#include <string.h>
#include <stdio.h>

static const char *TAG = "A_3_10";

static void trim_line(char *s)
{
    if (!s) return;
    size_t n = strlen(s);
    while (n > 0 && (s[n - 1] == '\n' || s[n - 1] == '\r')) {
        s[--n] = '\0';
    }
}

static void dispatch_test(xiaoa_func_t func)
{
    ESP_LOGI(TAG, "command=%s", xiaoa_func_to_name(func));
    A_3_7_dispatch_cmd(func, NULL);
}

void A_3_10_console_test_line(const char *line)
{
    if (!line) return;

    if (strcmp(line, "A1") == 0)       { dispatch_test(FUNC_A1); return; }
    if (strcmp(line, "A2") == 0)       { dispatch_test(FUNC_A2); return; }
    if (strcmp(line, "B1") == 0)       { dispatch_test(FUNC_B1); return; }
    if (strcmp(line, "B2") == 0)       { dispatch_test(FUNC_B2); return; }
    if (strcmp(line, "B3") == 0)       { dispatch_test(FUNC_B3); return; }
    if (strcmp(line, "B4_20") == 0)    { dispatch_test(FUNC_B4_20); return; }
    if (strcmp(line, "B4_40") == 0)    { dispatch_test(FUNC_B4_40); return; }
    if (strcmp(line, "B4_60") == 0)    { dispatch_test(FUNC_B4_60); return; }
    if (strcmp(line, "C1_good") == 0)  { dispatch_test(FUNC_C1_GOOD); return; }
    if (strcmp(line, "C1_bad") == 0)   { dispatch_test(FUNC_C1_BAD); return; }
    if (strcmp(line, "C1_hot") == 0)   { dispatch_test(FUNC_C1_HOT); return; }
    if (strcmp(line, "C1_dry") == 0)   { dispatch_test(FUNC_C1_DRY); return; }
    if (strcmp(line, "D1") == 0)       { dispatch_test(FUNC_D1); return; }
    if (strcmp(line, "D2") == 0)       { dispatch_test(FUNC_D2); return; }

    if (strcmp(line, "E1") == 0) {
        ESP_LOGI(TAG, "command=E1");
        xiaoa_core_post_voice_wakeup();
        return;
    }

    if (strncmp(line, "E2 ", 3) == 0) {
        ESP_LOGI(TAG, "command=E2 %s", line + 3);
        xiaoa_core_post_voice_text(line + 3, 90);
        return;
    }

    if (strcmp(line, "F1") == 0) {
        ESP_LOGI(TAG, "command=F1");
        A_3_9_fallback("CONSOLE_F1");
        return;
    }

    if (strcmp(line, "BTN_SHORT") == 0) {
        ESP_LOGI(TAG, "command=BTN_SHORT");
        core_input_t input = {0};
        input.type = CORE_INPUT_M1_EVENT;
        input.m1_event.code = M1_BTN_SHORT;
        input.m1_event.confidence = 100;
        input.m1_event.timestamp_ms = (uint32_t)core_now_ms();
        xiaoa_core_post_input(&input);
        return;
    }

    if (strcmp(line, "BTN_LONG") == 0) {
        ESP_LOGI(TAG, "command=BTN_LONG");
        core_input_t input = {0};
        input.type = CORE_INPUT_M1_EVENT;
        input.m1_event.code = M1_BTN_LONG;
        input.m1_event.confidence = 100;
        input.m1_event.timestamp_ms = (uint32_t)core_now_ms();
        xiaoa_core_post_input(&input);
        return;
    }

    if (strcmp(line, "VOICE_ENV") == 0) {
        ESP_LOGI(TAG, "command=VOICE_ENV");
        xiaoa_core_post_voice_text("现在空气怎么样", 90);
        return;
    }

    if (strcmp(line, "VOICE_FAN_ON") == 0) {
        ESP_LOGI(TAG, "command=VOICE_FAN_ON");
        xiaoa_core_post_voice_text("打开风扇", 90);
        return;
    }

    if (strcmp(line, "VOICE_FAN_OFF") == 0) {
        ESP_LOGI(TAG, "command=VOICE_FAN_OFF");
        xiaoa_core_post_voice_text("关闭风扇", 90);
        return;
    }

    if (strcmp(line, "VOICE_FAN_ON_ALT") == 0) {
        ESP_LOGI(TAG, "command=VOICE_FAN_ON_ALT");
        xiaoa_core_post_voice_text("开风扇", 90);
        return;
    }

    if (strcmp(line, "VOICE_FAN_OFF_ALT") == 0) {
        ESP_LOGI(TAG, "command=VOICE_FAN_OFF_ALT");
        xiaoa_core_post_voice_text("关风扇", 90);
        return;
    }

    if (strcmp(line, "VOICE_FAIL") == 0) {
        ESP_LOGI(TAG, "command=VOICE_FAIL");
        xiaoa_core_post_voice_fail();
        return;
    }

    if (strcmp(line, "M1_A1") == 0) {
        ESP_LOGI(TAG, "command=M1_A1");
        core_input_t input = {0};
        input.type = CORE_INPUT_M1_EVENT;
        input.m1_event.code = M1_A1;
        input.m1_event.confidence = 80;
        input.m1_event.timestamp_ms = (uint32_t)core_now_ms();
        xiaoa_core_post_input(&input);
        return;
    }

    if (strcmp(line, "M1_A2") == 0) {
        ESP_LOGI(TAG, "command=M1_A2");
        core_input_t input = {0};
        input.type = CORE_INPUT_M1_EVENT;
        input.m1_event.code = M1_A2;
        input.m1_event.confidence = 90;
        input.m1_event.timestamp_ms = (uint32_t)core_now_ms();
        xiaoa_core_post_input(&input);
        return;
    }

    if (strcmp(line, "M1_SENSOR_ERR") == 0) {
        ESP_LOGI(TAG, "command=M1_SENSOR_ERR");
        core_input_t input = {0};
        input.type = CORE_INPUT_M1_EVENT;
        input.m1_event.code = M1_SENSOR_ERR;
        input.m1_event.confidence = 100;
        input.m1_event.timestamp_ms = (uint32_t)core_now_ms();
        xiaoa_core_post_input(&input);
        return;
    }

    if (strcmp(line, "HELP") == 0) {
        printf("=== super_xiaoa test commands ===\n");
        printf("A1 A2 B1 B2 B3 B4_20 B4_40 B4_60\n");
        printf("C1_good C1_bad C1_hot C1_dry\n");
        printf("D1 D2 E1 E2 <text> F1\n");
        printf("BTN_SHORT BTN_LONG\n");
        printf("VOICE_ENV VOICE_FAN_ON VOICE_FAN_OFF\n");
        printf("VOICE_FAN_ON_ALT VOICE_FAN_OFF_ALT\n");
        printf("VOICE_FAIL M1_A1 M1_A2 M1_SENSOR_ERR\n");
        printf("HELP\n");
        return;
    }

    printf("Unknown command: %s (type HELP for list)\n", line);
}

void A_3_10_console_task(void *arg)
{
    /* 安装 USB Serial JTAG 驱动，让 stdin 能收到键盘输入 */
    usb_serial_jtag_driver_config_t usb_cfg = {
        .rx_buffer_size = 256,
        .tx_buffer_size = 256,
    };
    ESP_ERROR_CHECK(usb_serial_jtag_driver_install(&usb_cfg));
    esp_vfs_usb_serial_jtag_use_driver();

    ESP_LOGI(TAG, "console ready — type HELP then Enter");

    vTaskDelay(pdMS_TO_TICKS(500));

    char line[128];
    int pos = 0;

    printf("xiaoa> ");
    fflush(stdout);

    for (;;) {
        uint8_t byte;
        int len = usb_serial_jtag_read_bytes(&byte, 1, pdMS_TO_TICKS(50));
        if (len <= 0) {
            continue;
        }
        int c = (int)byte;

        if (c == '\n' || c == '\r') {
            printf("\n");
            line[pos] = '\0';
            if (pos > 0) {
                A_3_10_console_test_line(line);
            }
            pos = 0;
            printf("xiaoa> ");
            fflush(stdout);
        } else if (c == '\b' || c == 127) {
            /* backspace */
            if (pos > 0) {
                pos--;
                printf("\b \b");
                fflush(stdout);
            }
        } else if (pos < (int)(sizeof(line) - 1)) {
            line[pos++] = (char)c;
            putchar(c);  /* echo */
            fflush(stdout);
        }
    }
}

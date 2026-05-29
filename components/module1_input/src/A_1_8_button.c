/**
 * A_1_8: Boot按键
 * 【已完成，不需改动】
 */
#include "board_pins.h"
#include "m1_protocol.h"
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

static const char *TAG = "A_1_8_BTN";

/* ===== 引脚配置，统一使用board_pins.h定义 ===== */
#define BTN_GPIO          BOARD_BUTTON_GPIO    /* ESP32-C5 Boot按键 (GPIO9) */
#define BTN_DEBOUNCE_MS   50
#define BTN_LONG_PRESS_MS 1500

static int64_t s_btn_press_start_ms = 0;
static bool s_btn_pressed = false;
static int64_t now_ms(void) { return (int64_t)(xTaskGetTickCount() * portTICK_PERIOD_MS); }

bool A_1_8_button_init(void)
{
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << BTN_GPIO),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    esp_err_t ret = gpio_config(&io_conf);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "gpio_config failed: %s", esp_err_to_name(ret));
        return false;
    }
    ESP_LOGI(TAG, "init ok, GPIO=%d", BTN_GPIO);
    return true;
}

bool A_1_8_button_get_event(m1_event_t *event)
{
    if (event == NULL) return false;

    int level = gpio_get_level(BTN_GPIO);
    int64_t t = now_ms();

    if (level == 0 && !s_btn_pressed) {
        s_btn_pressed = true;
        s_btn_press_start_ms = t;
    } else if (level == 1 && s_btn_pressed) {
        s_btn_pressed = false;
        int64_t held = t - s_btn_press_start_ms;
        if (held < BTN_DEBOUNCE_MS) return false;

        event->code = (held >= BTN_LONG_PRESS_MS) ? M1_BTN_LONG : M1_BTN_SHORT;
        event->confidence = 100;
        event->timestamp_ms = (uint32_t)t;
        ESP_LOGI(TAG, "button: %s (%lldms)",
                 event->code == M1_BTN_LONG ? "LONG" : "SHORT", held);
        return true;
    }
    return false;
}

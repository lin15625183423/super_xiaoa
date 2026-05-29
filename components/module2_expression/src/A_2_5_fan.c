/**
 * A_2_5: 风扇控制
 * 【已完成，不需改动】
 */
#include "expression.h"
#include "board_pins.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include <string.h>

static const char *TAG = "M2_FAN";

static int s_fan_on = 0;

void A_2_5_fan_init(void)
{
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << BOARD_FAN_GPIO),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    gpio_config(&io_conf);
    gpio_set_level(BOARD_FAN_GPIO, 0);    /* 默认关 */
    ESP_LOGI(TAG, "init ok, GPIO=%d", BOARD_FAN_GPIO);
}

void expression_set_fan(const char *fan_cmd)
{
    if (!fan_cmd) return;
    if (strcmp(fan_cmd, "ON") == 0) {
        gpio_set_level(BOARD_FAN_GPIO, 1);
        s_fan_on = 1;
        ESP_LOGI(TAG, "ON");
    } else if (strcmp(fan_cmd, "OFF") == 0) {
        gpio_set_level(BOARD_FAN_GPIO, 0);
        s_fan_on = 0;
        ESP_LOGI(TAG, "OFF");
    }
    /* "NONE" 不操作 */
}

int m2_fan_is_on(void) { return s_fan_on; }

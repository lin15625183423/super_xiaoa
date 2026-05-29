/**
 * A_2_3: WS2812B灯环
 * 【已完成，不需改动】
 */
#include "expression.h"
#include "board_pins.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "esp_rom_sys.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <string.h>
#include <stdlib.h>

static const char *TAG = "M2_LIGHT";

/* 灯光ID → RGB颜色映射表（真机上微调这些值） */
typedef struct { const char *id; uint8_t r; uint8_t g; uint8_t b; } light_color_t;
static const light_color_t s_color_map[] = {
    { "灯光A", 255, 255, 200 },   /* 柔和白 低亮度 */
    { "灯光B", 255, 180, 50  },   /* 暖橙 */
    { "灯光C", 80,  150, 255 },   /* 冷蓝 */
    { "灯光D", 200, 80,  255 },   /* 粉紫 */
    { "灯光E", 80,  255, 200 },   /* 青绿 */
    { NULL, 0, 0, 0 }
};

static bool s_light_inited = false;

/*
 * NOP-based短延时（~数十ns级）
 * 在160MHz RISC-V上，每次循环约2-3个周期（~15ns）
 * 加上gpio_set_level的开销，实际延时略大
 */
static inline void delay_nops(int count)
{
    for (volatile int i = 0; i < count; i++) {
        __asm__ volatile("nop");
    }
}

/*
 * WS2812B 单bit时序（GRB格式，MSB先发）
 * 时序要求（容差±150ns）：
 *   - 0码: H≈350ns, L≈800ns
 *   - 1码: H≈800ns, L≈450ns
 *
 * 关中断保证时序精度，gpio_set_level调用本身有开销
 */
static IRAM_ATTR void ws2812b_send_byte(uint8_t byte)
{
    for (int i = 7; i >= 0; i--) {
        if (byte & (1 << i)) {
            /* 1码: 高800ns, 低450ns */
            gpio_set_level(BOARD_WS2812_DIN, 1);
            delay_nops(60);              /* ~800ns */
            gpio_set_level(BOARD_WS2812_DIN, 0);
            delay_nops(25);              /* ~450ns */
        } else {
            /* 0码: 高350ns, 低800ns */
            gpio_set_level(BOARD_WS2812_DIN, 1);
            delay_nops(18);              /* ~350ns */
            gpio_set_level(BOARD_WS2812_DIN, 0);
            delay_nops(60);              /* ~800ns */
        }
    }
}

/* 发送一帧（所有LED的GRB数据）+ 复位信号 */
static IRAM_ATTR void ws2812b_refresh(const uint8_t *pixels, int num_leds)
{
    portDISABLE_INTERRUPTS();

    /* 发送每个LED的GRB数据（3字节） */
    for (int led = 0; led < num_leds; led++) {
        uint8_t g = pixels[led * 3 + 0];
        uint8_t r = pixels[led * 3 + 1];
        uint8_t b = pixels[led * 3 + 2];
        ws2812b_send_byte(g);
        ws2812b_send_byte(r);
        ws2812b_send_byte(b);
    }

    portENABLE_INTERRUPTS();

    /* 复位: 低电平 >50µs */
    esp_rom_delay_us(60);
}

static void ws2812b_set_all(uint8_t r, uint8_t g, uint8_t b)
{
    uint8_t pixels[BOARD_WS2812_NUM_LEDS * 3];
    for (int i = 0; i < BOARD_WS2812_NUM_LEDS; i++) {
        pixels[i * 3 + 0] = g;
        pixels[i * 3 + 1] = r;
        pixels[i * 3 + 2] = b;
    }
    ws2812b_refresh(pixels, BOARD_WS2812_NUM_LEDS);
}

void A_2_3_light_init(void)
{
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << BOARD_WS2812_DIN),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    gpio_config(&io_conf);
    gpio_set_level(BOARD_WS2812_DIN, 0);

    /* 初始全灭 */
    uint8_t black[BOARD_WS2812_NUM_LEDS * 3];
    memset(black, 0, sizeof(black));
    ws2812b_refresh(black, BOARD_WS2812_NUM_LEDS);

    s_light_inited = true;
    ESP_LOGI(TAG, "init ok, GPIO=%d LEDs=%d (GPIO bit-bang)", BOARD_WS2812_DIN, BOARD_WS2812_NUM_LEDS);
}

void expression_set_light(const char *light_id)
{
    if (!light_id || !s_light_inited) return;

    /* 查颜色表 */
    for (int i = 0; s_color_map[i].id != NULL; i++) {
        if (strcmp(light_id, s_color_map[i].id) == 0) {
            ws2812b_set_all(s_color_map[i].r, s_color_map[i].g, s_color_map[i].b);
            ESP_LOGI(TAG, "set %s RGB=(%d,%d,%d)",
                     light_id, s_color_map[i].r, s_color_map[i].g, s_color_map[i].b);
            return;
        }
    }
    ESP_LOGW(TAG, "unknown light: %s", light_id);
}

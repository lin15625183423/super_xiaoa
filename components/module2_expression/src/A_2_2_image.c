/**
 * A_2_2: LCD图片显示
 * 【施工中】队员C负责
 */
#include "expression.h"
#include "board_pins.h"
#include "esp_lcd_panel_io.h"
#include "esp_lcd_panel_vendor.h"
#include "esp_lcd_panel_ops.h"
#include "driver/spi_master.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <string.h>
#include <stdlib.h>

static const char *TAG = "M2_IMAGE";

static esp_lcd_panel_handle_t s_lcd_panel = NULL;

/* ST7789P3 初始化命令序列 (来自ESP-SensairShuttle官方factory_demo) */
static const uint8_t st7789_init_cmds[][16] = {
    {0x11, 0, 120},                          // Sleep Out, delay 120ms
    {0x36, 1, 0, 0x00},                      // Memory Access Control
    {0x3A, 1, 0, 0x05},                      // 16-bit color
    {0xB2, 5, 0, 0x0C, 0x0C, 0x00, 0x33, 0x33}, // Porch Setting
    {0xB7, 1, 0, 0x05},                      // Gate Control
    {0xBB, 1, 0, 0x21},                      // VCOM
    {0xC0, 1, 0, 0x2C},                      // LCM Control
    {0xC2, 1, 0, 0x01},                      // VDV and VRH Enable
    {0xC3, 1, 0, 0x15},                      // VRH Set
    {0xC6, 1, 0, 0x0F},                      // Frame Rate
    {0xD0, 2, 0, 0xA4, 0xA1},               // Power Control
    {0xD6, 1, 0, 0xA1},                      // Gate output GND in sleep
    {0x21, 0, 0},                            // Inversion On
    {0x29, 0, 0},                            // Display On
};

/* 图片ID → 文件名映射 */
static const char *image_map[] = {
    "P1", "img_idle.png",
    "P2", "img_blink.png",
    "P3", "img_sleep.png",
    "P4", "img_hug.png",
    "P5", "img_dizzy.png",
    "P6", "img_wait.png",
    "P7", "img_env.png",
    "P8", "img_fan_on.png",
    "P9", "img_fan_off.png",
    "P10", "img_ai.png",
    NULL
};

void A_2_2_image_init(void)
{
    ESP_LOGI(TAG, "init start");

    /* LCD电源控制 - 先拉高GPIO5点亮背光 */
    gpio_config_t pwr_conf = {
        .pin_bit_mask = (1ULL << BOARD_LCD_PWR),
        .mode = GPIO_MODE_OUTPUT,
    };
    gpio_config(&pwr_conf);
    gpio_set_level(BOARD_LCD_PWR, 1);     /* 开背光电源 */

    /* SPI总线 */
    spi_bus_config_t bus_cfg = {
        .mosi_io_num = BOARD_LCD_MOSI,
        .miso_io_num = -1,
        .sclk_io_num = BOARD_LCD_SCLK,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
        .max_transfer_sz = BOARD_LCD_H_RES * 80 * 2,   /* 80行缓冲 */
    };
    esp_err_t bus_err = spi_bus_initialize(BOARD_LCD_SPI_HOST, &bus_cfg, SPI_DMA_CH_AUTO);
    if (bus_err != ESP_OK) {
        ESP_LOGW(TAG, "SPI bus init failed: %s (LCD not available)", esp_err_to_name(bus_err));
        s_lcd_panel = NULL;
        return;
    }

    /* 创建LCD面板IO */
    esp_lcd_panel_io_handle_t io_handle = NULL;
    esp_lcd_panel_io_spi_config_t io_cfg = {
        .dc_gpio_num = BOARD_LCD_DC,
        .cs_gpio_num = BOARD_LCD_CS,
        .pclk_hz = BOARD_LCD_SPI_FREQ_HZ,
        .lcd_cmd_bits = 8,
        .lcd_param_bits = 8,
        .spi_mode = BOARD_LCD_SPI_MODE,          /* SPI mode 3 */
        .trans_queue_depth = 10,
    };
    esp_err_t io_err = esp_lcd_new_panel_io_spi((esp_lcd_spi_bus_handle_t)BOARD_LCD_SPI_HOST, &io_cfg, &io_handle);
    if (io_err != ESP_OK) {
        ESP_LOGW(TAG, "panel IO init failed: %s", esp_err_to_name(io_err));
        return;
    }

    /* 创建面板（ST7789P3） */
    esp_lcd_panel_dev_config_t panel_cfg = {
        .reset_gpio_num = BOARD_LCD_RST,
        .color_space = ESP_LCD_COLOR_SPACE_RGB,
        .bits_per_pixel = 16,
    };
    esp_err_t panel_err = esp_lcd_new_panel_st7789(io_handle, &panel_cfg, &s_lcd_panel);
    if (panel_err != ESP_OK) {
        ESP_LOGW(TAG, "panel create failed: %s", esp_err_to_name(panel_err));
        return;
    }

    /* 硬件/软件复位 */
    esp_lcd_panel_reset(s_lcd_panel);

    /* 发送ST7789P3 vendor_specific_init命令序列 */
    for (int i = 0; i < sizeof(st7789_init_cmds) / sizeof(st7789_init_cmds[0]); i++) {
        const uint8_t *entry = st7789_init_cmds[i];
        uint8_t cmd = entry[0];
        int data_len = entry[1];
        int delay_ms = entry[2];

        if (data_len > 0) {
            esp_lcd_panel_io_tx_param(io_handle, cmd, &entry[3], data_len);
        } else {
            esp_lcd_panel_io_tx_param(io_handle, cmd, NULL, 0);
        }

        if (delay_ms > 0) {
            vTaskDelay(pdMS_TO_TICKS(delay_ms));
        }
    }

    /* 设置显示方向 */
    esp_lcd_panel_mirror(s_lcd_panel, true, false);
    esp_lcd_panel_disp_on_off(s_lcd_panel, true);

    /* 清屏为黑色 */
    uint16_t *black = calloc(BOARD_LCD_H_RES, sizeof(uint16_t));
    if (black) {
        for (int y = 0; y < BOARD_LCD_V_RES; y++) {
            esp_lcd_panel_draw_bitmap(s_lcd_panel, 0, y, BOARD_LCD_H_RES, y + 1, black);
        }
        free(black);
    }

    ESP_LOGI(TAG, "init ok, %dx%d SPI@%dMHz mode=%d",
             BOARD_LCD_H_RES, BOARD_LCD_V_RES,
             BOARD_LCD_SPI_FREQ_HZ / 1000000, BOARD_LCD_SPI_MODE);
}

/*
 * ========== 施工标注 ==========
 * ■ 状态：半实装（SPI+LCD初始化已完成，本函数内部未实装）
 * ■ 负责人：队员C
 * ■ 改动范围：draw_bitmap() 函数内部
 * ■ 改动步骤：
 *   1. 从 /spiffs/ 目录读取 PNG 文件（文件名由 image_file 参数指定）
 *   2. 解码 PNG 为 RGB565 像素数据（可用 lodepng 或预转换为 raw）
 *   3. 调用 esp_lcd_panel_draw_bitmap() 将像素写入 ST7789 LCD
 *   4. 注意：LCD 分辨率 240×284，图片需匹配或居中
 * ■ 接口约束（禁止修改）：
 *   - 上层调用: void expression_set_image(const char *image_id)
 *   - image_id 取值: "P1"~"P10"（由上层映射到 img_xxx.png 文件名）
 *   - 文件路径: /spiffs/img_idle.png, /spiffs/img_dizzy.png 等
 *   - LCD 驱动句柄: 已在 A_2_2_image_init() 中创建，直接使用全局 panel_handle
 * ■ 硬件接线：
 *   - 设备: ST7789P3 LCD (240×284px)
 *   - 接口: SPI2, MOSI=GPIO23, SCLK=GPIO24, CS=GPIO25, DC=GPIO26
 *   - 背光: GPIO5 (HIGH=亮，已在init中开启)
 *   - 接线: LCD 排线插入开发板 LCD 连接器
 * ■ 测试方法：
 *   - 串口输入 "B1" → 屏幕应显示 img_idle.png（待机表情）
 *   - 串口输入 "A1" → 屏幕应显示 img_hug.png（拿起表情）
 *   - 串口输入 "A2" → 屏幕应显示 img_dizzy.png（摇晃表情）
 *   - 如果只显示白屏/黑屏，检查 SPIFFS 是否正确挂载
 * =============================
 */
void expression_set_image(const char *image_id)
{
    if (!image_id || !s_lcd_panel) return;

    /* 查文件名 */
    const char *file = "unknown";
    for (int i = 0; image_map[i] != NULL; i += 2) {
        if (strcmp(image_id, image_map[i]) == 0) {
            file = image_map[i + 1];
            break;
        }
    }
    ESP_LOGI(TAG, "set %s -> %s", image_id, file);

    /* TODO: 队员C实装
     * 调用 esp_lcd_panel_draw_bitmap(panel, 0, 0, BOARD_LCD_H_RES, BOARD_LCD_V_RES, (uint16_t*)img_data);
     * img_data 根据image_id选择对应RGB565数组
     */
}

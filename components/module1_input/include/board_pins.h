/**
 * @file board_pins.h
 * @brief ESP-SensairShuttle v1.0 硬件引脚统一定义
 *
 * 【重要】所有GPIO分配基于ESP-SensairShuttle v1.0官方原理图
 * 本文件是唯一的引脚定义来源，禁止在其他文件中硬编码GPIO号
 *
 * ┌─────────────────────────────────────────────────────────┐
 * │ 引脚分配总表 (ESP32-C5 / ESP-SensairShuttle v1.0)       │
 * ├──────────┬──────┬────────┬──────────────────────────────┤
 * │ 功能      │ GPIO │ 板载/外接│ 说明                         │
 * ├──────────┼──────┼────────┼──────────────────────────────┤
 * │ PA Enable │  1   │ 板载    │ 功放使能 HIGH=扬声器通电      │
 * │ I2C SDA   │  2   │ 板载    │ BMI270+BME690+Touch共用      │
 * │ I2C SCL   │  3   │ 板载    │                              │
 * │ Mic ADC   │  4   │ 板载    │ ADC1_CH4 模拟麦克风           │
 * │ LCD PWR   │  5   │ 板载    │ 背光/电源 HIGH=亮             │
 * │ Boot BTN  │  9   │ 板载    │ 按键(低有效)                  │
 * │ SPK PDM-  │ 10   │ 板载    │ PDM反相输出                   │
 * │ SPK PDM+  │ 11   │ 板载    │ PDM正相DOUT                   │
 * │ Fan MOSFET│ 12   │ 外接    │ 面包板→MOSFET IN              │
 * │ WS2812B   │ 15   │ 板载    │ RGB接口DIN                    │
 * │ LCD MOSI  │ 23   │ 板载    │ SPI DATA0                    │
 * │ LCD SCLK  │ 24   │ 板载    │ SPI CLK                      │
 * │ LCD CS    │ 25   │ 板载    │ SPI CS                       │
 * │ LCD DC    │ 26   │ 板载    │ 数据/命令                     │
 * └──────────┴──────┴────────┴──────────────────────────────┘
 *
 * 禁用GPIO: 16-22(Flash), 13-14(USB-JTAG)
 * 谨慎GPIO: 0,2,7,27,28(启动配置脚)
 */

#ifndef BOARD_PINS_H
#define BOARD_PINS_H

#include "driver/gpio.h"
#include "hal/adc_types.h"

/* ─── I2C 总线 (传感器+触摸共用) ─── */
#define BOARD_I2C_SDA          GPIO_NUM_2   /* 板载: ShuttleBoard连接器 + 外置I2C接口 */
#define BOARD_I2C_SCL          GPIO_NUM_3   /* 板载: ShuttleBoard连接器 + 外置I2C接口 */
#define BOARD_I2C_PORT         I2C_NUM_0
#define BOARD_I2C_FREQ_HZ      100000       /* 100kHz (官方factory_demo配置) */

/* ─── I2C 设备地址 ─── */
#define BOARD_BMI270_ADDR      0x68         /* IMU (SDO=GND时) */
#define BOARD_BME690_ADDR      0x76         /* 环境传感器 (SDO=GND时) */
#define BOARD_CST816S_ADDR     0x15         /* 触摸IC */

/* ─── LCD SPI 接口 (ST7789P3, 4-line SPI) ─── */
#define BOARD_LCD_MOSI         GPIO_NUM_23  /* 板载: LCD排线 DATA0 */
#define BOARD_LCD_SCLK         GPIO_NUM_24  /* 板载: LCD排线 CLK */
#define BOARD_LCD_CS           GPIO_NUM_25  /* 板载: LCD排线 CS */
#define BOARD_LCD_DC           GPIO_NUM_26  /* 板载: LCD排线 DC */
#define BOARD_LCD_RST          GPIO_NUM_NC  /* 不使用(-1)，硬件无RST线 */
#define BOARD_LCD_PWR          GPIO_NUM_5   /* 板载: 背光/电源控制 HIGH=亮 */
#define BOARD_LCD_H_RES        240          /* 水平像素 */
#define BOARD_LCD_V_RES        284          /* 垂直像素 */
#define BOARD_LCD_SPI_HOST     SPI2_HOST
#define BOARD_LCD_SPI_FREQ_HZ  (20 * 1000 * 1000)  /* 20MHz */
#define BOARD_LCD_SPI_MODE     3            /* SPI Mode 3 (CPOL=1, CPHA=1) */

/* ─── 音频输出 (I2S PDM TX) ─── */
#define BOARD_SPK_PDM_DOUT     GPIO_NUM_11  /* 板载: Speaker连接器(HC-1.25-2P) PDM正相 */
#define BOARD_SPK_PDM_DOUT_N   GPIO_NUM_10  /* 板载: Speaker连接器 PDM反相输出 */
#define BOARD_PA_ENABLE        GPIO_NUM_1   /* 板载: 功放使能 HIGH=扬声器通电 */
#define BOARD_AUDIO_SAMPLE_RATE 16000       /* 16kHz */

/* ─── 麦克风 (ADC模拟采集，不占I2S) ─── */
#define BOARD_MIC_ADC_CHANNEL  ADC_CHANNEL_4  /* GPIO4 = ADC1_CH4 */
#define BOARD_MIC_GPIO         GPIO_NUM_4     /* 板载: Mic连接器(HC-1.25-2P) */

/* ─── WS2812B RGB灯环 ─── */
#define BOARD_WS2812_DIN       GPIO_NUM_15  /* 板载: RGB 3pin接口 DIN */
#define BOARD_WS2812_NUM_LEDS  8            /* 8颗灯珠(WS2812B灯环) */

/* ─── 风扇 MOSFET 控制 ─── */
#define BOARD_FAN_GPIO         GPIO_NUM_12  /* 外接: 面包板杜邦线→MOSFET模块IN */

/* ─── Boot 按键 ─── */
#define BOARD_BUTTON_GPIO      GPIO_NUM_9   /* 板载: Boot按键(低电平有效) */

#endif /* BOARD_PINS_H */

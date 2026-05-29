/**
 * A_1_7: 环境数据读取
 * 【施工中】队员B负责
 */
#include "board_pins.h"
#include "m1_protocol.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

static const char *TAG = "A_1_7_ENV";
#define ENV_UPDATE_INTERVAL_MS 5000
#define ENV_EVENT_INTERVAL_MS  30000

extern void m1_update_env_cache(float temp, float humi, float pres, float gas, m1_env_level_t level);
extern int64_t m1_get_last_env_update_ms(void);
extern void m1_set_last_env_update_ms(int64_t ms);
extern int64_t m1_get_last_env_event_ms(void);
extern void m1_set_last_env_event_ms(int64_t ms);
extern bool m1_get_env(float *temperature, float *humidity,
                       float *pressure, float *gas_resistance,
                       m1_env_level_t *env_level);

static int64_t now_ms(void) { return (int64_t)(xTaskGetTickCount() * portTICK_PERIOD_MS); }

static m1_env_level_t compute_env_level(float temperature, float humidity, float gas_resistance)
{
    if (temperature >= 30.0f)     return ENV_HOT;
    if (humidity <= 35.0f)        return ENV_DRY;
    if (humidity >= 75.0f)        return ENV_HUMID;
    if (gas_resistance < 6000.0f) return ENV_BAD;
    return ENV_GOOD;
}

bool A_1_7_env_init(void)
{
    ESP_LOGI(TAG, "mock init (BME690 driver not yet integrated)");
    return true;
}

/*
 * ========== 施工标注 ==========
 * ■ 状态：MOCK（当前返回硬编码 T=26.0, H=55.0, P=1013.25, Gas=50000）
 * ■ 负责人：队员B
 * ■ 改动范围：本函数内的数据读取部分
 * ■ 改动步骤：
 *   1. 初始化 BME690（I2C 配置、芯片ID校验、oversampling设置）
 *   2. 配置 gas heater（300°C / 100ms）
 *   3. 在循环中触发强制测量、等待完成、读取真实数据
 *   4. 替换当前的硬编码赋值
 *   5. 保持调用 m1_post_env_data() 不变
 * ■ 接口约束（禁止修改）：
 *   - 函数签名: void env_read_task(void *arg)
 *   - 输出: 必须设置 temperature(°C), humidity(%), pressure(hPa), gas_resistance(Ω)
 *   - 投递函数: m1_post_env_data(temp, hum, press, gas) — 不可改名或改参数
 *   - 采样周期: 保持 30秒
 * ■ 硬件接线：
 *   - 设备: BME690 (ShuttleBoard)
 *   - 接口: I2C, SDA=GPIO2, SCL=GPIO3, 地址=0x76
 *   - 接线: ShuttleBoard 插入开发板背面 Shuttle 连接器（板载，无需额外接线）
 *   - 配置: T/H/P oversampling=x2, gas heater=300°C/100ms
 * ■ 测试方法：
 *   - 烧录后观察串口每30秒打印 "M1_C1_DATA saved: T=xx.x H=xx.x level=x"
 *   - 对传感器哈气 → 湿度值应明显上升
 *   - 温度值应接近室温（20-30°C），不再是固定的26.0
 * =============================
 */
bool A_1_7_env_read(float *temperature, float *humidity,
                     float *pressure, float *gas_resistance,
                     m1_env_level_t *env_level)
{
    float t = 26.0f, h = 55.0f, p = 1012.0f, g = 12000.0f;
    m1_env_level_t level = compute_env_level(t, h, g);
    if (temperature)    *temperature = t;
    if (humidity)       *humidity = h;
    if (pressure)       *pressure = p;
    if (gas_resistance) *gas_resistance = g;
    if (env_level)      *env_level = level;
    return true;
}

bool A_1_7_env_update_event(m1_event_t *event)
{
    if (event == NULL) return false;
    int64_t t = now_ms();
    if (t - m1_get_last_env_update_ms() >= ENV_UPDATE_INTERVAL_MS) {
        m1_set_last_env_update_ms(t);
        float temp = 26.0f, humi = 55.0f, pres = 1012.0f, gas = 12000.0f;
        m1_env_level_t level = compute_env_level(temp, humi, gas);
        m1_update_env_cache(temp, humi, pres, gas, level);
    }
    int64_t last_evt = m1_get_last_env_event_ms();
    if (last_evt > 0 && (t - last_evt) < ENV_EVENT_INTERVAL_MS) return false;
    m1_set_last_env_event_ms(t);
    event->code = M1_C1_DATA;
    event->confidence = 100;
    event->timestamp_ms = (uint32_t)t;
    m1_get_env(&event->temperature, &event->humidity,
               &event->pressure, &event->gas_resistance,
               &event->env_level);
    ESP_LOGD(TAG, "env data event: T=%.1f H=%.1f level=%d",
             event->temperature, event->humidity, event->env_level);
    return true;
}

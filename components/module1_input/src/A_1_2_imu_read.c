/**
 * A_1_2: IMU数据读取
 * 【施工中】队员A负责
 */
#include "board_pins.h"
#include "m1_protocol.h"
#include "esp_log.h"

static const char *TAG = "A_1_2_IMU";

bool A_1_2_imu_init(void)
{
    ESP_LOGI(TAG, "mock init (BMI270 driver not yet integrated)");
    return true;
}

/*
 * ========== 施工标注 ==========
 * ■ 状态：MOCK（当前返回硬编码 ax=0.1, ay=0.0, az=9.8）
 * ■ 负责人：队员A
 * ■ 改动范围：本函数内的数据读取部分
 * ■ 改动步骤：
 *   1. 初始化 BMI270（I2C 配置、芯片ID校验、电源模式设置）
 *   2. 在循环中读取真实 加速度(ax/ay/az) 和 陀螺仪(gx/gy/gz)
 *   3. 替换当前的硬编码赋值
 *   4. 保持调用 m1_post_imu_data(&raw) 不变
 * ■ 接口约束（禁止修改）：
 *   - 函数签名: void imu_read_task(void *arg)
 *   - 输出结构体: m1_raw_imu_t，必须填充 ax/ay/az(单位g) gx/gy/gz(单位dps)
 *   - 投递函数: m1_post_imu_data(&raw) — 不可改名或改参数
 *   - 采样周期: 保持 50ms (20Hz)
 * ■ 硬件接线：
 *   - 设备: BMI270 (ShuttleBoard)
 *   - 接口: I2C, SDA=GPIO2, SCL=GPIO3, 地址=0x68
 *   - 接线: ShuttleBoard 插入开发板背面 Shuttle 连接器（板载，无需额外接线）
 *   - 配置: 加速度±4g/100Hz, 陀螺仪±500dps/100Hz
 * ■ 测试方法：
 *   - 烧录后摇晃设备 → 串口应出现 "A_1_3: shake detected, strength=x.x"
 *   - 拿起设备 → 串口应出现 "A_1_4: picked_up detected"
 *   - 串口输入 "M1_A2" 可单独测试摇晃链路（绕过传感器）
 * =============================
 */
bool A_1_2_imu_read(float *ax, float *ay, float *az,
                     float *gx, float *gy, float *gz,
                     float *acc_strength, float *gyro_strength)
{
    if (ax) *ax = 0.0f;
    if (ay) *ay = 0.0f;
    if (az) *az = 1.0f;
    if (gx) *gx = 0.0f;
    if (gy) *gy = 0.0f;
    if (gz) *gz = 0.0f;
    if (acc_strength) *acc_strength = 1.0f;
    if (gyro_strength) *gyro_strength = 0.0f;
    ESP_LOGD(TAG, "mock read: acc=%.2f gyro=%.1f",
             acc_strength ? *acc_strength : 0,
             gyro_strength ? *gyro_strength : 0);
    return true;
}

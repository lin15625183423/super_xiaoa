#ifndef XIAOA_TASK_ID_H
#define XIAOA_TASK_ID_H

/**
 * 开发任务编号定义
 *
 * 命名规则:
 *   A_1_x = 模块1开发任务 (队员A负责)
 *   A_2_x = 模块2开发任务 (队员B负责)
 *   A_3_x = 模块3开发任务 (队长/队员C负责)
 *
 * 注意: A_1_x / A_2_x / A_3_x 是开发任务编号，
 *       不是模块间传输编号(M1_xxx)，
 *       也不是作品功能编号(A1/A2/B1...)
 */

/* ========== 模块1：感知输入模块，队员A负责 ========== */
#define TASK_A_1_1   "A_1_1"  /* 模块1协议与总初始化 */
#define TASK_A_1_2   "A_1_2"  /* BMI270原始数据读取 */
#define TASK_A_1_3   "A_1_3"  /* A2摇晃检测，输出 M1_A2 */
#define TASK_A_1_4   "A_1_4"  /* A1拿起检测，输出 M1_A1 */
#define TASK_A_1_5   "A_1_5"  /* B4无互动计时 */
#define TASK_A_1_6   "A_1_6"  /* B3睡觉候选 */
#define TASK_A_1_7   "A_1_7"  /* BME690环境数据读取与等级判断 */
#define TASK_A_1_8   "A_1_8"  /* Boot按键短按/长按 */
#define TASK_A_1_9   "A_1_9"  /* 传感器异常输出 */

/* ========== 模块2：外形与表达执行模块，队员B负责 ========== */
#define TASK_A_2_1   "A_2_1"  /* 模块2统一表达接口 */
#define TASK_A_2_2   "A_2_2"  /* P1-P10图片显示 */
#define TASK_A_2_3   "A_2_3"  /* 灯光A-E执行 */
#define TASK_A_2_4   "A_2_4"  /* V1-V15本地音频播放 */
#define TASK_A_2_5   "A_2_5"  /* D1/D2风扇控制 */
#define TASK_A_2_6   "A_2_6"  /* 外壳与资源文件整理 */

/* ========== 模块3：AI智能体与行为控制模块 ========== */

/* CORE主控部分，队长负责 */
#define TASK_A_3_1   "A_3_1"  /* CORE类型、事件、状态定义 */
#define TASK_A_3_2   "A_3_2"  /* CORE初始化与主任务 */
#define TASK_A_3_3   "A_3_3"  /* 模块1事件路由 */
#define TASK_A_3_4   "A_3_4"  /* 语音文字路由 */
#define TASK_A_3_5   "A_3_5"  /* 功能到表达指令映射 */
#define TASK_A_3_6   "A_3_6"  /* 状态机与优先级判断 */
#define TASK_A_3_7   "A_3_7"  /* 表达指令分发 */
#define TASK_A_3_8   "A_3_8"  /* AI流程调度 */
#define TASK_A_3_9   "A_3_9"  /* 异常兜底 */
#define TASK_A_3_10  "A_3_10" /* 串口/Mock测试入口 */

/* AI语音部分，队员C负责 */
#define TASK_A_3_11  "A_3_11" /* 语音唤醒事件输入 */
#define TASK_A_3_12  "A_3_12" /* ASR文字输入 */
#define TASK_A_3_13  "A_3_13" /* AI请求接口 */
#define TASK_A_3_14  "A_3_14" /* TTS播放接口 */
#define TASK_A_3_15  "A_3_15" /* personality_id保存与prompt */

#endif /* XIAOA_TASK_ID_H */

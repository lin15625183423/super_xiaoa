# CORE主控逻辑说明

## 系统状态机

```
S_IDLE (待机)
  ├── B2眨眼 -> S_BLINK -> S_IDLE
  ├── B3睡觉 -> S_SLEEP -> (按键/摇晃唤醒) -> S_IDLE
  ├── A1拿起 -> S_LOCAL_REACT -> S_IDLE
  ├── A2摇晃 -> S_DIZZY -> S_IDLE
  ├── 语音唤醒 -> S_WAKEUP -> S_LISTENING -> S_THINKING -> S_SPEAKING -> S_IDLE
  ├── 异常 -> S_ERROR -> S_IDLE
  └── B4等待 -> (播报后回) S_IDLE
```

---

## 模块1事件路由 (A_3_3)

| M1事件 | -> 功能 | 说明 |
|--------|--------|------|
| M1_A1 | FUNC_A1 | 被拿起 |
| M1_A2 | FUNC_A2 | 被摇晃 |
| M1_B4_20 | FUNC_B4_20 | 无互动20秒 |
| M1_B4_40 | FUNC_B4_40 | 无互动40秒 |
| M1_B4_60 | FUNC_B4_60 | 无互动60秒 |
| M1_B3 | FUNC_B3 | 睡觉候选 |
| M1_C1_DATA | 只保存 | 保存环境数据，不主动播报 |
| M1_BTN_SHORT | personality_id+1 | 切换人格预览 |
| M1_BTN_LONG | FUNC_PERSONA_CONFIRM | 确认人格 |
| M1_SENSOR_ERR | FUNC_F1 | 传感器异常兜底 |

---

## 语音文字路由 (A_3_4)

| 语音关键词 | -> 功能 | 说明 |
|-----------|--------|------|
| "现在空气怎么样" 等 | FUNC_C1_xxx | 调用 m1_get_env()，按 env_level 路由 |
| "开风扇" 等 | FUNC_D1 | 开风扇 |
| "关风扇" 等 | FUNC_D2 | 关风扇 |
| 空文本/低置信度 | FUNC_F1 | 异常兜底 |
| 其他 | FUNC_E2_THINKING | 调用 ai_client_start() |

---

## AI异常处理

| 异常 | -> 动作 |
|------|--------|
| AI超时 | F1 |
| AI空回复 | F1 |
| AI网络错误 | F1 |
| TTS失败 | F1 |
| 模块2执行错误 | F1 |
| 传感器异常 | F1 |

F1统一：P10 + 灯光C + V14，执行完回 S_IDLE。

---

## 优先级与冷却规则

- A2摇晃冷却3秒
- A1拿起冷却2秒
- S_THINKING/S_SPEAKING 期间不允许 B3/B4 打断
- B2眨眼只允许在 S_IDLE
- B3睡觉只允许在 S_IDLE 且模块2不忙且AI不忙
- 模块2 busy 时低优先级事件丢弃，高优先级 force 打断
- F1执行完回到 S_IDLE

---

## personality_id 切换逻辑

- BTN_SHORT: personality_id + 1（循环1-5）
- BTN_LONG: 确认当前 personality_id，播放 aud_persona_done.wav
- 短按用于预览，长按用于确认

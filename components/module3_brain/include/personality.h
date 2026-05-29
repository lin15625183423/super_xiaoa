#ifndef PERSONALITY_H
#define PERSONALITY_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * personality_id 范围: 1-5
 *   1: 元气活泼型
 *   2: 温柔贴心型
 *   3: 冷静稳重型
 *   4: 傲娇毒舌型
 *   5: 学习陪跑型
 */

/**
 * 加载 personality_id (A_3_15)
 * @return 当前 personality_id (1-5)
 */
int personality_load(void);

/**
 * 保存 personality_id (A_3_15)
 * @param personality_id 人格ID (1-5)
 */
void personality_save(int personality_id);

/**
 * 获取人格对应的 prompt (A_3_15)
 * @param personality_id 人格ID (1-5)
 * @return prompt 字符串
 */
const char *personality_get_prompt(int personality_id);

#ifdef __cplusplus
}
#endif

#endif /* PERSONALITY_H */

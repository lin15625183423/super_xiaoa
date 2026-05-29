#ifndef AI_CLIENT_H
#define AI_CLIENT_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * AI客户端初始化 (A_3_13)
 */
void ai_client_init(void);

/**
 * 发起AI请求 (A_3_13)
 * @param question      用户问题文本
 * @param personality_id 当前人格ID (1-5)
 * @return true=请求已发起, false=失败
 */
bool ai_client_start(const char *question, int personality_id);

/**
 * 轮询AI响应 (A_3_13)
 * @param reply      回复文本缓冲区
 * @param reply_size 缓冲区大小
 * @param done       是否完成
 * @param failed     是否失败
 * @return true=有新数据, false=无新数据
 */
bool ai_client_poll(char *reply,
                    int reply_size,
                    bool *done,
                    bool *failed);

#ifdef __cplusplus
}
#endif

#endif /* AI_CLIENT_H */

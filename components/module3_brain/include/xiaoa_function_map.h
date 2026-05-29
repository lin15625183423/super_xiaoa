#ifndef XIAOA_FUNCTION_MAP_H
#define XIAOA_FUNCTION_MAP_H

#include "expression.h"
#include "xiaoa_core_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * 功能到表达指令映射 (A_3_5)
 * 将 xiaoa_func_t 转换为 expression_cmd_t
 *
 * @param func 作品功能编号
 * @param text 附加文本 (AI回复时使用)
 * @return 对应的表达指令
 */
expression_cmd_t A_3_5_make_cmd(xiaoa_func_t func, const char *text);

/**
 * 打印 expression_cmd_t 所有字段 (A_3_5)
 */
void A_3_5_print_cmd(const expression_cmd_t *cmd);

#ifdef __cplusplus
}
#endif

#endif /* XIAOA_FUNCTION_MAP_H */

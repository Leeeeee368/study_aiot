#ifndef SMF_PORT_H
#define SMF_PORT_H

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>

/*配置选项：启用层次状态机支持*/
#define CONFIG_SMF_ANCESTOR_SUPPORT 1

/*配置选项：启用初始转换支持*/
#define CONFIG_SMF_INITIAL_TRANSITION 0 

/*日志宏替换*/
#define LOG_ERR(fmt, ...) fprintf(stderr, "[SMF ERROR] " fmt "\n", ##__VA_ARGS__)

/*Zephyr工具宏替换*/
#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof((arr)[0]))

/* 完整的宏链定义 */
#define BOOL(x) ___BOOL(x)
#define ___BOOL(x) ____BOOL_##x
#define ____BOOL_0 0
#define ____BOOL_1 1

#define COND_CODE(flag, code, else_code) \
    _COND_CODE(BOOL(flag), code, else_code)

#define _COND_CODE(flag, code, else_code) \
    __COND_CODE(flag, code, else_code)

#define __COND_CODE(flag, code, else_code) \
    ___COND_CODE_##flag(code, else_code)

#define ___COND_CODE_0(code, else_code) else_code
#define ___COND_CODE_1(code, else_code) code

/* IF_ENABLED 宏 */
#define IF_ENABLED(config, code) COND_CODE(config, code, )
#define IF_ENABLED_EVAL(config, code) COND_CODE(config, code, )

/*空的日志模块注册（原zephyr需要）*/
#define LOG_MODULE_REGISTER(module)

#endif /* SMF_PORT_H */
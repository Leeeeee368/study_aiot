#ifndef TUTORIAL_COMMON_H
#define TUTORIAL_COMMON_H

#include "../include/smf/include/smf.h"
#include <stdint.h>
#include <stdio.h>
#include <unistd.h>

/* BIT宏定义（Zephyr风格） */
#define BIT(n) (1UL << (n))

/* 简单的毫秒延迟函数 */
static inline void ms_delay(uint32_t ms)
{
    usleep(ms * 1000);
}

#endif /* TUTORIAL_COMMON_H */

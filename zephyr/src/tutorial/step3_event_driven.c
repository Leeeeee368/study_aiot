#include "tutorial_common.h"
#include <string.h>
#include <pthread.h>
#include <time.h>

/* 状态枚举定义 */
enum demo_state {
    S0,
    S1
};

/* 事件定义 */
#define EVENT_BTN_PRESS BIT(0)

/* 前向声明状态表 */
static const struct smf_state demo_states[];

/* 用户自定义对象 - 必须以smf_ctx作为第一个成员 */
struct s_object {
    struct smf_ctx ctx;  /* 必须是第一个成员 */
    int32_t events;     /* 接收到的事件标志 */
    bool running;       /* 运行标志 */
} s_obj;

/* 模拟按键事件生成线程 */
static void* button_simulator_thread(void* arg)
{
    struct s_object* s = (struct s_object*)arg;
    int button_count = 0;
    int max_buttons = 5;  /* 模拟5次按键 */
    
    printf("[按键模拟器] 启动，将模拟%d次按键事件\n", max_buttons);
    
    while (s->running && button_count < max_buttons) {
        ms_delay(2000);  /* 每2秒模拟一次按键 */
        
        button_count++;
        printf("[按键模拟器] 模拟按键事件 #%d\n", button_count);
        
        /* 在实际Zephyr环境中，这里会是GPIO中断回调调用k_event_post */
        /* 在Linux环境下，我们直接设置事件标志 */
        s->events |= EVENT_BTN_PRESS;
    }
    
    printf("[按键模拟器] 完成，退出线程\n");
    return NULL;
}

/* 状态S0的entry回调 */
static void s0_entry(void *o)
{
    printf("[S0] entry: 进入状态S0\n");
}

/* 状态S0的run回调 */
static enum smf_state_result s0_run(void *o)
{
    struct s_object *s = (struct s_object *)o;
    
    /* 检查按键事件 */
    if (s->events & EVENT_BTN_PRESS) {
        printf("[S0] run: 检测到按键事件，转移到S1\n");
        s->events &= ~EVENT_BTN_PRESS;  /* 清除事件标志 */
        smf_set_state(SMF_CTX(s), &demo_states[S1]);
    } else {
        printf("[S0] run: 等待按键事件...\n");
    }
    
    return SMF_EVENT_HANDLED;
}

/* 状态S0的exit回调 */
static void s0_exit(void *o)
{
    printf("[S0] exit: 离开状态S0\n");
}

/* 状态S1的entry回调 */
static void s1_entry(void *o)
{
    printf("[S1] entry: 进入状态S1\n");
}

/* 状态S1的run回调 */
static enum smf_state_result s1_run(void *o)
{
    struct s_object *s = (struct s_object *)o;
    
    /* 检查按键事件 */
    if (s->events & EVENT_BTN_PRESS) {
        printf("[S1] run: 检测到按键事件，转移到S0\n");
        s->events &= ~EVENT_BTN_PRESS;  /* 清除事件标志 */
        smf_set_state(SMF_CTX(s), &demo_states[S0]);
    } else {
        printf("[S1] run: 等待按键事件...\n");
    }
    
    return SMF_EVENT_HANDLED;
}

/* 状态S1的exit回调 */
static void s1_exit(void *o)
{
    printf("[S1] exit: 离开状态S1\n");
}

/* 状态表：定义每个状态的entry/run/exit函数 */
static const struct smf_state demo_states[] = {
    [S0] = SMF_CREATE_STATE(s0_entry, s0_run, s0_exit, NULL, NULL),
    [S1] = SMF_CREATE_STATE(s1_entry, s1_run, s1_exit, NULL, NULL),
};

int main(void)
{
    int32_t ret;
    pthread_t button_thread;

    printf("========================================\n");
    printf("步骤3：事件驱动状态机示例\n");
    printf("========================================\n");
    printf("状态转换流程: S0 <-> S1 (按键切换)\n\n");
    printf("关键点:\n");
    printf("  1. 使用事件标志实现事件驱动\n");
    printf("  2. 状态机在run回调中检查事件\n");
    printf("  3. 模拟GPIO按键中断触发状态切换\n");
    printf("  4. 在实际Zephyr环境中使用k_event机制\n\n");

    /* 初始化用户对象 */
    memset(&s_obj, 0, sizeof(s_obj));
    s_obj.events = 0;
    s_obj.running = true;

    /* 设置初始状态 */
    smf_set_initial(SMF_CTX(&s_obj), &demo_states[S0]);

    /* 启动按键模拟线程 */
    if (pthread_create(&button_thread, NULL, button_simulator_thread, &s_obj) != 0) {
        printf("错误：无法创建按键模拟线程\n");
        return -1;
    }

    /* 运行状态机 */
    while (s_obj.running) {
        ret = smf_run_state(SMF_CTX(&s_obj));
        if (ret) {
            printf("状态机终止，返回值=%d\n", ret);
            break;
        }
        ms_delay(500);  /* 状态机循环间隔 */
    }

    /* 等待按键模拟线程结束 */
    s_obj.running = false;
    pthread_join(button_thread, NULL);

    printf("\n========================================\n");
    printf("事件驱动状态机示例完成\n");
    printf("========================================\n");

    return 0;
}

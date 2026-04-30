#include "tutorial_common.h"
#include <string.h>

/* 状态枚举定义 */
enum demo_state {
    S0,
    S1,
    S2
};

/* 前向声明状态表 */
static const struct smf_state demo_states[];

/* 用户自定义对象 - 必须以smf_ctx作为第一个成员 */
struct s_object {
    struct smf_ctx ctx;  /* 必须是第一个成员 */
    uint32_t cycle_count;
} s_obj;

/* 状态S0的entry回调 */
static void s0_entry(void *o)
{
    struct s_object *s = (struct s_object *)o;
    printf("[S0] entry: 进入状态S0\n");
}

/* 状态S0的run回调 */
static enum smf_state_result s0_run(void *o)
{
    struct s_object *s = (struct s_object *)o;
    s->cycle_count++;
    printf("[S0] run: 循环次数=%d, 延迟1秒后转移到S1\n", s->cycle_count);
    ms_delay(1000);
    smf_set_state(SMF_CTX(s), &demo_states[S1]);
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
    printf("[S1] run: 延迟1秒后转移到S2\n");
    ms_delay(1000);
    smf_set_state(SMF_CTX(&s_obj), &demo_states[S2]);
    return SMF_EVENT_HANDLED;
}

/* 状态S1的exit回调 */
static void s1_exit(void *o)
{
    printf("[S1] exit: 离开状态S1\n");
}

/* 状态S2的entry回调 */
static void s2_entry(void *o)
{
    printf("[S2] entry: 进入状态S2\n");
}

/* 状态S2的run回调 */
static enum smf_state_result s2_run(void *o)
{
    printf("[S2] run: 延迟1秒后转移到S0\n");
    ms_delay(1000);
    smf_set_state(SMF_CTX(&s_obj), &demo_states[S0]);
    return SMF_EVENT_HANDLED;
}

/* 状态S2的exit回调 */
static void s2_exit(void *o)
{
    printf("[S2] exit: 离开状态S2\n");
}

/* 状态表：定义每个状态的entry/run/exit函数 */
static const struct smf_state demo_states[] = {
    [S0] = SMF_CREATE_STATE(s0_entry, s0_run, s0_exit, NULL, NULL),
    [S1] = SMF_CREATE_STATE(s1_entry, s1_run, s1_exit, NULL, NULL),
    [S2] = SMF_CREATE_STATE(s2_entry, s2_run, s2_exit, NULL, NULL),
};

int main(void)
{
    int32_t ret;
    uint32_t max_cycles = 9;  /* 运行9个周期后停止 */

    printf("========================================\n");
    printf("步骤1：平面状态机示例\n");
    printf("========================================\n");
    printf("状态转换流程: S0 -> S1 -> S2 -> S0 (循环)\n\n");

    /* 初始化用户对象 */
    memset(&s_obj, 0, sizeof(s_obj));
    s_obj.cycle_count = 0;

    /* 设置初始状态 */
    smf_set_initial(SMF_CTX(&s_obj), &demo_states[S0]);

    /* 运行状态机 */
    while (s_obj.cycle_count < max_cycles) {
        ret = smf_run_state(SMF_CTX(&s_obj));
        if (ret) {
            printf("状态机终止，返回值=%d\n", ret);
            break;
        }
    }

    printf("\n========================================\n");
    printf("平面状态机示例完成\n");
    printf("========================================\n");

    return 0;
}

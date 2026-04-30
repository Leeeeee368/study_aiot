#include "tutorial_common.h"
#include <string.h>

int a;

/* 状态枚举定义 */
enum demo_state {
    PARENT,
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

/* 父状态PARENT的entry回调 */
static void parent_entry(void *o)
{
    printf("[PARENT] entry: 父状态进入（在子状态entry之前执行）\n");
}

/* 父状态PARENT的run回调 */
static enum smf_state_result parent_run(void *o)
{
    struct s_object *s = (struct s_object *)o;
    printf("[PARENT] run: 父状态运行（仅在子状态无转移时执行）\n");
    if(a<=5)
    {
        a++;
        printf("a:%d\n",a);
        return SMF_EVENT_PROPAGATE;
    }
    else
    {
        smf_set_state(SMF_CTX(s), &demo_states[S0]);
        return SMF_EVENT_HANDLED;
    }
}

/* 父状态PARENT的exit回调 */
static void parent_exit(void *o)
{
    printf("[PARENT] exit: 父状态退出（在子状态exit之后执行）\n");
}

/* 子状态S0的run回调 */
static enum smf_state_result s0_run(void *o)
{
    struct s_object *s = (struct s_object *)o;
    s->cycle_count++;
    printf("[S0] run: 循环次数=%d, 延迟1秒后转移到S1\n", s->cycle_count);
    ms_delay(1);
    smf_set_state(SMF_CTX(s), &demo_states[S1]);
    return SMF_EVENT_HANDLED;
}

/* 子状态S1的run回调 */
static enum smf_state_result s1_run(void *o)
{
    printf("[S1] run: 延迟1秒后转移到S2\n");
    ms_delay(1);
    smf_set_state(SMF_CTX(&s_obj), &demo_states[S2]);
    return SMF_EVENT_HANDLED;
}

/* 独立状态S2的entry回调 */
static void s2_entry(void *o)
{
    printf("[S2] entry: 进入独立状态S2（无父状态）\n");
}

/* 独立状态S2的run回调 */
static enum smf_state_result s2_run(void *o)
{
    printf("[S2] run: 延迟1秒后转移到S0\n");
    ms_delay(1);
    smf_set_state(SMF_CTX(&s_obj), &demo_states[S0]);
    return SMF_EVENT_HANDLED;
}

/* 独立状态S2的exit回调 */
static void s2_exit(void *o)
{
    printf("[S2] exit: 离开独立状态S2\n");
}

/* 状态表：定义每个状态的entry/run/exit函数 */
static const struct smf_state demo_states[] = {
    /* 父状态不包含run回调 */
    [PARENT] = SMF_CREATE_STATE(parent_entry, parent_run, parent_exit, NULL, NULL),
    /* 子状态S0和S1共享PARENT作为父状态，没有entry/exit回调 */
    [S0] = SMF_CREATE_STATE(NULL, s0_run, NULL, &demo_states[PARENT], NULL),
    [S1] = SMF_CREATE_STATE(NULL, s1_run, NULL, &demo_states[PARENT], NULL),
    /* 状态S2是独立状态，有完整的entry/run/exit回调，无父状态 */
    [S2] = SMF_CREATE_STATE(s2_entry, s2_run, s2_exit, NULL, NULL),
};

int main(void)
{
    int32_t ret;
    uint32_t max_cycles = 6;  /* 运行6个周期后停止 */

    printf("========================================\n");
    printf("步骤2：分层状态机示例\n");
    printf("========================================\n");
    printf("状态结构:\n");
    printf("  PARENT (父状态)\n");
    printf("    ├── S0 (子状态)\n");
    printf("    └── S1 (子状态)\n");
    printf("  S2 (独立状态)\n\n");
    printf("关键点:\n");
    printf("  1. 父状态entry在子状态entry之前执行\n");
    printf("  2. 子状态间转换不触发父状态entry/exit\n");
    printf("  3. 父状态exit在子状态exit之后执行\n");
    printf("  4. 父状态run在子状态run之后执行（仅当子状态无转移时）\n\n");

    /* 初始化用户对象 */
    memset(&s_obj, 0, sizeof(s_obj));
    s_obj.cycle_count = 0;

    /* 设置初始状态为S0（子状态） */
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
    printf("分层状态机示例完成\n");
    printf("========================================\n");

    return 0;
}

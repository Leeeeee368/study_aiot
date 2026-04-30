#include "cmd_parser_smf.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>

/*状态定义*/
enum {
    S_IDLE,   /*空闲，等待命令*/
    S_CMD,    /*解析命令名*/
    S_PARAM,  /*解析参数*/
    S_EXEC    /*执行命令*/
};

/*状态表*/
static const struct smf_state states[];

/*命令执行函数*/
static void do_exec(const char *cmd, const char *param)
{
    if(strcmp(cmd, "SET") == 0)
        printf("执行SET命令，参数=%s\n", param);
    else if(strcmp(cmd, "GET") == 0)
        printf("执行GET命令，参数=%s\n", param);
    else
        printf("未知命令：%s\n", cmd);
}

/*IDLE状态：进入时清空缓冲区*/
static void st_idle_entry(void *o)
{
    parser_ctx_t *ctx = o;
    ctx->cmd_len = 0;
    ctx->param_len = 0;
    ctx->cmd[0] = 0;
    ctx->param[0] = 0;
}

/*IDLE状态：等待字母开始命令*/
static enum smf_state_result st_idle_run(void *o)
{
    parser_ctx_t *ctx = o;
    if(isalpha(ctx->ch)) {
        ctx->cmd[ctx->cmd_len++] = ctx->ch;
        smf_set_state(SMF_CTX(ctx), &states[S_CMD]); /*进入CMD状态*/
    }
    return SMF_EVENT_HANDLED;
}

/*CMD状态：解析命令名*/
static enum smf_state_result st_cmd_run(void *o)
{
    parser_ctx_t *ctx = o;
    if(ctx->ch == ':') {
        /*遇到冒号，命令名结束，开始解析参数*/
        ctx->cmd[ctx->cmd_len] = 0;
        smf_set_state(SMF_CTX(ctx), &states[S_PARAM]);
    } else if(ctx->ch == '\n') {
        /*遇到换行，无参数命令，直接执行*/
        ctx->cmd[ctx->cmd_len] = 0;
        smf_set_state(SMF_CTX(ctx), &states[S_EXEC]);
    } else if(isalnum(ctx->ch) && ctx->cmd_len < BUF_SIZE-1) {
        /*继续收集命令字符*/
        ctx->cmd[ctx->cmd_len++] = ctx->ch;
    } else if(!isspace(ctx->ch)) {
        /*无效字符，复位状态机*/
        smf_set_state(SMF_CTX(ctx), &states[S_IDLE]);
    }
    return SMF_EVENT_HANDLED;
}

/*PARAM状态：解析参数*/
static enum smf_state_result st_param_run(void *o)
{
    parser_ctx_t *ctx = o;
    if(ctx->ch == '\n') {
        /*遇到换行，参数结束，执行命令*/
        ctx->param[ctx->param_len] = 0;
        smf_set_state(SMF_CTX(ctx), &states[S_EXEC]);
    } else if(isalnum(ctx->ch) && ctx->param_len < BUF_SIZE-1) {
        /*继续收集参数字符*/
        ctx->param[ctx->param_len++] = ctx->ch;
    } else if(!isspace(ctx->ch)) {
        /*无效字符，复位状态机*/
        smf_set_state(SMF_CTX(ctx), &states[S_IDLE]);
    }
    return SMF_EVENT_HANDLED;
}

/*EXEC状态：进入时执行命令*/
static void st_exec_entry(void *o)
{
    parser_ctx_t *ctx = o;
    do_exec(ctx->cmd, ctx->param);
}

/*EXEC状态：执行完立即返回IDLE*/
static enum smf_state_result st_exec_run(void *o)
{
    parser_ctx_t *ctx = o;
    smf_set_state(SMF_CTX(ctx), &states[S_IDLE]);
    return SMF_EVENT_HANDLED;
}

/*状态表：定义每个状态的entry/run/exit函数*/
static const struct smf_state states[] = {
    [S_IDLE]  = SMF_CREATE_STATE(st_idle_entry, st_idle_run, NULL, NULL, NULL),
    [S_CMD]   = SMF_CREATE_STATE(NULL, st_cmd_run, NULL, NULL, NULL),
    [S_PARAM] = SMF_CREATE_STATE(NULL, st_param_run, NULL, NULL, NULL),
    [S_EXEC]  = SMF_CREATE_STATE(st_exec_entry, st_exec_run, NULL, NULL, NULL),
};

/*初始化状态机*/
void parser_init(parser_ctx_t *ctx)
{
    memset(ctx, 0, sizeof(*ctx));
    smf_set_initial(SMF_CTX(ctx), &states[S_IDLE]); /*设置初始状态为IDLE*/
}

/*输入字符，驱动状态机运行*/
void parser_input(parser_ctx_t *ctx, char c)
{
    ctx->ch = c;
    smf_run_state(SMF_CTX(ctx)); /*执行当前状态的run函数*/
}
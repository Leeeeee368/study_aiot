#ifndef CMD_PARSER_SMF_H
#define CMD_PARSER_SMF_H

#include "../include/smf/include/smf.h"
#include <stdint.h>

#define BUF_SIZE 32

typedef struct {
    struct smf_ctx ctx;
    char cmd[BUF_SIZE];
    char param[BUF_SIZE];
    uint8_t cmd_len;
    uint8_t param_len;
    char ch;
} parser_ctx_t;

void parser_init(parser_ctx_t*ctx);
void parser_input(parser_ctx_t *ctx, char c);

#endif
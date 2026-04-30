#include "cmd_parser_smf.h"
#include <stdio.h>
#include <string.h>

static void test_cmd(parser_ctx_t* ctx, const char *s)
{
    printf("\n>%s", s);
    size_t len = strlen(s);
    for (size_t i = 0; i < len; i++)
    {
        parser_input(ctx, s[i]);
    }
    parser_input(ctx, '\n');
}

int main(void)
{
    parser_ctx_t ctx;
    parser_init(&ctx);
    
    printf("Zephyr SMF命令解析器\n");
    
    test_cmd(&ctx, "GET:temp\n");
    test_cmd(&ctx, "SET:led\n");
    test_cmd(&ctx, "READ\n");
    
    return 0;
}
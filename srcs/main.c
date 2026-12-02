#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parser/parser.h"
#include "build/builtins.h"
#include "executor/executor.h"
#include "history/history.h"

#define MAX_LINE 1024

int main(void)
{
    char line[MAX_LINE];
    char *args[MAX_ARGS];

    while (1)
    {
        printf("myshell> ");
        fflush(stdout);

        if (fgets(line, sizeof(line), stdin) == NULL)
        {
            printf("\n");
            break ;
        }

        // Suporte para !n (re-executar comando n do histórico)
        if (line[0] == '!' && line[1] >= '1' && line[1] <= '9')
        {
            int n = atoi(&line[1]);
            const char *old_cmd = get_history(n);
            if (!old_cmd)
            {
                printf("myshell: evento !%d nao encontrado\n", n);
                continue ;
            }
            printf("%s\n", old_cmd);
            strncpy(line, old_cmd, MAX_LINE - 1);
            line[MAX_LINE - 1] = '\0';
        }

        add_history(line);

        if (parse_command(line, args) == 0)
            continue ;

        execute_line(args);
    }
    return (0);
}
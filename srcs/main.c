#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parser/parser.h"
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
            break;

        // Repetir comando do historico (!1, !2, etc.)
        if (line[0] == '!' && line[1] >= '1' && line[1] <= '9')
        {
            const char *cmd = get_history(atoi(&line[1]));
            if (!cmd)
            {
                printf("Comando nao encontrado no historico\n");
                continue;
            }
            printf("%s\n", cmd);
            strcpy(line, cmd);
        }

        add_history(line);

        if (parse_command(line, args) > 0)
            execute_line(args);
    }
    return 0;
}
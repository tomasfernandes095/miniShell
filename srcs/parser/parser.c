#include <stdlib.h>
#include <string.h>
#include "parser.h"

int parse_command(char *line, char **args)
{
    int i = 0;
    char *token = strtok(line, " \t\r\n");

    while (token != NULL && i < MAX_ARGS - 1)
    {
        // Se comecar por $, substitui pela variavel de ambiente
        if (token[0] == '$' && token[1] != '\0')
        {
            char *val = getenv(token + 1);
            args[i++] = val ? val : "";
        }
        else
            args[i++] = token;

        token = strtok(NULL, " \t\r\n");
    }
    args[i] = NULL;
    return i;
}
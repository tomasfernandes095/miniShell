#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <direct.h>
#include "builtins.h"
#include "../history/history.h"

int is_builtin(char *cmd)
{
    if (!cmd)
        return (0);
    return (strcmp(cmd, "exit") == 0 || strcmp(cmd, "quit") == 0 ||
            strcmp(cmd, "cd") == 0 || strcmp(cmd, "help") == 0 ||
            strcmp(cmd, "clear") == 0 || strcmp(cmd, "pwd") == 0 ||
            strcmp(cmd, "history") == 0 || strcmp(cmd, "export") == 0 ||
            strcmp(cmd, "env") == 0);
}

int execute_builtin(char **args)
{
    if (strcmp(args[0], "exit") == 0 || strcmp(args[0], "quit") == 0)
    {
        printf("A terminar myshell...\n");
        exit(0);
    }
    else if (strcmp(args[0], "cd") == 0)
    {
        char *path = args[1];
        if (path == NULL)
            path = getenv("USERPROFILE");
        if (path == NULL || _chdir(path) != 0)
            perror("myshell: cd");
    }
    else if (strcmp(args[0], "pwd") == 0)
    {
        char cwd[1024];
        if (_getcwd(cwd, sizeof(cwd)) != NULL)
            printf("%s\n", cwd);
        else
            perror("myshell: pwd");
    }
    else if (strcmp(args[0], "history") == 0)
    {
        print_history();
    }
    else if (strcmp(args[0], "export") == 0)
    {
        if (args[1] && strchr(args[1], '='))
            _putenv(args[1]);
        else
            fprintf(stderr, "Uso: export VAR=valor\n");
    }
    else if (strcmp(args[0], "env") == 0)
    {
        for (int i = 0; _environ[i] != NULL; i++)
            printf("%s\n", _environ[i]);
    }
    else if (strcmp(args[0], "help") == 0)
    {
        printf("\n\033[1;36m+-------------------------------------------------------------------+\033[0m\n");
        printf("\033[1;36m|\033[0m                    \033[1;33mMYSHELL - MANUAL DE AJUDA\033[0m                      \033[1;36m|\033[0m\n");
        printf("\033[1;36m+-------------------------------------------------------------------+\033[0m\n");
        printf("\033[1;36m|\033[0m \033[1;32mcd [dir]\033[0m     -> Muda de diretoria (sem argumentos vai para HOME)  \033[1;36m|\033[0m\n");
        printf("\033[1;36m|\033[0m \033[1;32mpwd\033[0m          -> Mostra o caminho completo da diretoria atual      \033[1;36m|\033[0m\n");
        printf("\033[1;36m|\033[0m \033[1;32mhistory\033[0m      -> Mostra o historico de comandos (!n re-executa)    \033[1;36m|\033[0m\n");
        printf("\033[1;36m|\033[0m \033[1;32mexport V=val\033[0m -> Define uma variavel de ambiente ($V para usar)    \033[1;36m|\033[0m\n");
        printf("\033[1;36m|\033[0m \033[1;32menv\033[0m          -> Lista todas as variaveis de ambiente              \033[1;36m|\033[0m\n");
        printf("\033[1;36m|\033[0m \033[1;32mclear\033[0m        -> Limpa todo o texto do ecra                        \033[1;36m|\033[0m\n");
        printf("\033[1;36m|\033[0m \033[1;32mhelp\033[0m         -> Exibe este painel de ajuda                        \033[1;36m|\033[0m\n");
        printf("\033[1;36m|\033[0m \033[1;32mexit / quit\033[0m  -> Encerra o shell e volta ao sistema operativo      \033[1;36m|\033[0m\n");
        printf("\033[1;36m+-------------------------------------------------------------------+\033[0m\n");
        printf("\033[1;36m|\033[0m \033[0;37mSuporta tambem: & (background), > e < (redirecionamento), | (pipe)\033[1;36m|\033[0m\n");
        printf("\033[1;36m+-------------------------------------------------------------------+\033[0m\n\n");
    }
    else if (strcmp(args[0], "clear") == 0)
    {
        system("cls");
    }
    return (1);
}
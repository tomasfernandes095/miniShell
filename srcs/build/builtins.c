#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <direct.h>
#include "builtins.h"
#include "../history/history.h"

int is_builtin(char *cmd)
{
    if (!cmd) return 0;
    return (!strcmp(cmd, "exit") || !strcmp(cmd, "quit") ||
            !strcmp(cmd, "cd") || !strcmp(cmd, "pwd") ||
            !strcmp(cmd, "history") || !strcmp(cmd, "export") ||
            !strcmp(cmd, "env") || !strcmp(cmd, "help") ||
            !strcmp(cmd, "clear"));
}

void execute_builtin(char **args)
{
    if (!strcmp(args[0], "exit") || !strcmp(args[0], "quit"))
        exit(0);

    else if (!strcmp(args[0], "cd"))
    {
        char *dir = args[1] ? args[1] : getenv("USERPROFILE");
        if (!dir || _chdir(dir) != 0)
            perror("cd");
    }
    else if (!strcmp(args[0], "pwd"))
    {
        char cwd[1024];
        if (_getcwd(cwd, sizeof(cwd)))
            printf("%s\n", cwd);
    }
    else if (!strcmp(args[0], "history"))
        print_history();

    else if (!strcmp(args[0], "export"))
    {
        if (args[1] && strchr(args[1], '='))
            _putenv(args[1]);
        else
            printf("Uso: export VAR=valor\n");
    }
    else if (!strcmp(args[0], "env"))
    {
        for (int i = 0; _environ[i] != NULL; i++)
            printf("%s\n", _environ[i]);
    }
    else if (!strcmp(args[0], "clear"))
        system("cls");

    else if (!strcmp(args[0], "help"))
    {
         
        printf("\n-------------------------------------------------------------------\n");
        printf("MYSHELL - MANUAL DE AJUDA                     \n");
        printf("---------------------------------------------------------------------\n");
        printf("cd [dir]     -> Muda de diretoria (sem argumentos vai para HOME) \n");
        printf("pwd          -> Mostra o caminho completo da diretoria atual     \n");
        printf("history-> Mostra o historico de comandos (!n re-executa)         \n");
        printf("export V=val -> Define uma variavel de ambiente ($V para usar)   \n");
        printf("env          -> Lista todas as variaveis de ambiente             \n");
        printf("clear       -> Limpa todo o texto do ecra                        \n");
        printf("help         -> Exibe este painel de ajuda                       \n");
        printf("exit / quit  -> Encerra o shell e volta ao sistema operativo     \n");
        printf("-------------------------------------------------------------------\n");
        printf("Suporta tambem: & (background), > e < (redirecionamento), | (pipe)\n");
        printf("-------------------------------------------------------------------\n\n");
    }
}
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <process.h>
#include <io.h>
#include <fcntl.h>
#include "executor.h"
#include "../build/builtins.h"

static void run_single(char **args, int bg)
{
    char *in_file = NULL;
    char *out_file = NULL;
    char *clean_args[64];
    int j = 0;

    // 1. Deteta redirecionamentos < e > e limpa os args
    for (int i = 0; args[i] != NULL; i++)
    {
        if (strcmp(args[i], ">") == 0 && args[i + 1])
            out_file = args[++i];
        else if (strcmp(args[i], "<") == 0 && args[i + 1])
            in_file = args[++i];
        else
            clean_args[j++] = args[i];
    }
    clean_args[j] = NULL;
    if (j == 0)
        return ;

    // Guarda os descritores originais do teclado e ecrã
    int saved_in = _dup(0);
    int saved_out = _dup(1);

    if (in_file)
    {
        int fd = _open(in_file, _O_RDONLY);
        if (fd < 0) { perror("myshell: <"); return; }
        _dup2(fd, 0);
        _close(fd);
    }
    if (out_file)
    {
        int fd = _open(out_file, _O_WRONLY | _O_CREAT | _O_TRUNC, 0644);
        if (fd < 0) { perror("myshell: >"); return; }
        _dup2(fd, 1);
        _close(fd);
    }

    // 2. Executa (builtin ou externo em foreground/background)
    if (is_builtin(clean_args[0]))
        execute_builtin(clean_args);
    else
    {
        int mode = bg ? _P_NOWAIT : _P_WAIT;
        intptr_t status = _spawnvp(mode, clean_args[0], (const char * const *)clean_args);
        if (status == -1)
            fprintf(stderr, "myshell: comando nao encontrado: %s\n", clean_args[0]);
        else if (bg)
            printf("[Processo iniciado em background]\n");
    }

    // Restaura teclado e ecrã originais
    _dup2(saved_in, 0);
    _dup2(saved_out, 1);
    _close(saved_in);
    _close(saved_out);
}

void execute_line(char **args)
{
    int bg = 0;
    int pipe_idx = -1;
    int count = 0;

    while (args[count] != NULL)
    {
        if (strcmp(args[count], "|") == 0)
            pipe_idx = count;
        count++;
    }

    // Verifica se termina em '&' (Background)
    if (count > 0 && strcmp(args[count - 1], "&") == 0)
    {
        bg = 1;
        args[count - 1] = NULL;
    }

    // Se existir um Pipe '|'
    if (pipe_idx != -1)
    {
        args[pipe_idx] = NULL;
        char **cmd1 = args;
        char **cmd2 = &args[pipe_idx + 1];
        int fd[2];

        if (_pipe(fd, 4096, _O_BINARY) == -1)
        {
            perror("myshell: pipe");
            return ;
        }

        int saved_out = _dup(1);
        _dup2(fd[1], 1);
        _close(fd[1]);
        _spawnvp(_P_WAIT, cmd1[0], (const char * const *)cmd1);
        _dup2(saved_out, 1);
        _close(saved_out);

        int saved_in = _dup(0);
        _dup2(fd[0], 0);
        _close(fd[0]);
        _spawnvp(_P_WAIT, cmd2[0], (const char * const *)cmd2);
        _dup2(saved_in, 0);
        _close(saved_in);
        return ;
    }

    run_single(args, bg);
}
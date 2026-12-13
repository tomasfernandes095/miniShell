#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <process.h>
#include <io.h>
#include <fcntl.h>
#include "executor.h"
#include "../build/builtins.h"

static void run_cmd(char **args, int bg)
{
    char *in = NULL, *out = NULL;
    char *cmd[64];
    int j = 0;

    // Separa os simbolos < e > dos argumentos do comando
    for (int i = 0; args[i] != NULL; i++)
    {
        if (!strcmp(args[i], ">") && args[i + 1])
            out = args[++i];
        else if (!strcmp(args[i], "<") && args[i + 1])
            in = args[++i];
        else
            cmd[j++] = args[i];
    }
    cmd[j] = NULL;
    if (j == 0) return;

    int saved_in = _dup(0);
    int saved_out = _dup(1);

    if (in)
    {
        int fd = _open(in, _O_RDONLY);
        if (fd < 0) { perror("Erro ficheiro entrada"); return; }
        _dup2(fd, 0);
        _close(fd);
    }
    if (out)
    {
        int fd = _open(out, _O_WRONLY | _O_CREAT | _O_TRUNC, 0644);
        if (fd < 0) { perror("Erro ficheiro saida"); return; }
        _dup2(fd, 1);
        _close(fd);
    }

    if (is_builtin(cmd[0]))
        execute_builtin(cmd);
    else
    {
        int mode = bg ? _P_NOWAIT : _P_WAIT;
        if (_spawnvp(mode, cmd[0], (const char * const *)cmd) == -1)
            printf("Comando nao encontrado: %s\n", cmd[0]);
    }

    _dup2(saved_in, 0);
    _dup2(saved_out, 1);
    _close(saved_in);
    _close(saved_out);
}

void execute_line(char **args)
{
    int bg = 0, pipe_pos = -1, n = 0;

    while (args[n] != NULL)
    {
        if (!strcmp(args[n], "|"))
            pipe_pos = n;
        n++;
    }

    // Verifica se termina em &
    if (n > 0 && !strcmp(args[n - 1], "&"))
    {
        bg = 1;
        args[n - 1] = NULL;
    }

    // Se houver pipe, liga a saida do 1o comando a entrada do 2o
    if (pipe_pos != -1)
    {
        args[pipe_pos] = NULL;
        int fd[2];
        if (_pipe(fd, 4096, _O_BINARY) == -1) { perror("pipe"); return; }

        int saved_out = _dup(1);
        _dup2(fd[1], 1);
        _close(fd[1]);
        _spawnvp(_P_WAIT, args[0], (const char * const *)args);
        _dup2(saved_out, 1);
        _close(saved_out);

        int saved_in = _dup(0);
        _dup2(fd[0], 0);
        _close(fd[0]);
        _spawnvp(_P_WAIT, args[pipe_pos + 1], (const char * const *)&args[pipe_pos + 1]);
        _dup2(saved_in, 0);
        _close(saved_in);
        return;
    }

    run_cmd(args, bg);
}
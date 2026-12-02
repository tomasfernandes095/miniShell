#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "history.h"

static char *hist[MAX_HISTORY];
static int  hist_count = 0;

void add_history(const char *line)
{
    if (!line || line[0] == '\0' || line[0] == '\n')
        return ;
    if (hist_count < MAX_HISTORY)
    {
        hist[hist_count] = _strdup(line);
        // Remove o '\n' do final se existir
        hist[hist_count][strcspn(hist[hist_count], "\r\n")] = '\0';
        hist_count++;
    }
}

void print_history(void)
{
    for (int i = 0; i < hist_count; i++)
        printf("  %d  %s\n", i + 1, hist[i]);
}

const char *get_history(int index)
{
    if (index < 1 || index > hist_count)
        return (NULL);
    return (hist[index - 1]);
}
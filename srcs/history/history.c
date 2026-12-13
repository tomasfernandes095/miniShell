#include <stdio.h>
#include <string.h>
#include "history.h"

static char *hist[MAX_HISTORY];
static int count = 0;

void add_history(const char *line)
{
    if (!line || line[0] == '\0' || line[0] == '\n')
        return;

    if (count < MAX_HISTORY)
    {
        hist[count] = _strdup(line);
        hist[count][strcspn(hist[count], "\r\n")] = '\0';
        count++;
    }
}

void print_history(void)
{
    for (int i = 0; i < count; i++)
        printf("%d: %s\n", i + 1, hist[i]);
}

const char *get_history(int index)
{
    if (index < 1 || index > count)
        return NULL;
    return hist[index - 1];
}
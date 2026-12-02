#ifndef HISTORY_H
# define HISTORY_H

# define MAX_HISTORY 50

void        add_history(const char *line);
void        print_history(void);
const char  *get_history(int index);

#endif
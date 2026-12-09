#ifndef UTILS_H
#define UTILS_H

# include "ipc.h"

# include <stddef.h>

void    print_error_system(const char *src);
void    print_msg(int fd, const char *msg);


void    sem_lock(int sem_id);
void    sem_unlock(int sem_id);


void    init_random(void);


size_t  random_range(size_t max);
void    random_position(size_t *x, size_t *y);


void    init_signals(void);


int     handle_args(int argc, char **argv);


void    display_map_unsafe(t_ipc *ipc);

#endif

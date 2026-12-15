#ifndef PLAYER_H
#define PLAYER_H

# include "ipc.h"
# include "bfs.h"

typedef struct  s_player {
    size_t  x;
    size_t  y;
    int     team_id;
    pid_t   pid;
}   t_player;


void    rush_player_unsafe(t_ipc *ipc, t_player *player, e_bfs_direction dir);
bool    add_player_safe(t_ipc *ipc, int team_id);
void    remove_player_safe(t_ipc *ipc);
void    remove_player_unsafe(t_ipc *ipc);

#endif

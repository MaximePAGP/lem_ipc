#ifndef PLAYER_H
#define PLAYER_H

# include "ipc.h"
# include "bfs.h"

# include <stdbool.h>


void    rush_player_unsafe(t_ipc *ipc, t_player *player, e_bfs_direction dir);
bool    add_player_safe(t_ipc *ipc, int team_id);
void    remove_player_safe(t_ipc *ipc);
void    remove_player_unsafe(t_ipc *ipc);

#endif

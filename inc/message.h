#ifndef MESSAGE_H
#define MESSAGE_H

# include "ipc.h"

void    send_target(int msg_id, t_player *player);
void    pick_target(int msg_id, t_player *player);
void    track_target(t_map *map, t_player *player);

#endif

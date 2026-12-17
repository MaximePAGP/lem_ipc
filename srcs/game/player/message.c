#include "../../../inc/ipc.h"
#include "../../../inc/player.h"
#include "../../../inc/message.h"
#include "../../../inc/utils.h"

#include <errno.h>


static    bool    receive_target(int msg_id, int team_id, t_target *out) {
    t_message   msg;

    if (msgrcv(msg_id, &msg, sizeof(msg.target), team_id, IPC_NOWAIT) == -1) {
        if (errno != ENOMSG && errno != EINTR)
            print_error_system("message.c: msgrcv");
        return (false);
    }

    *out = msg.target;
    return (true);
}


void    send_target(int msg_id, t_player *player) {
    t_message   msg;
    
    if (!player || !player->target.to_send ||
        player->target.team_id == EMPTY_CELL) return;

    msg.mtype = player->team_id;
    msg.target = player->target;

    if (msgsnd(msg_id, &msg, sizeof(msg.target), IPC_NOWAIT) != -1) {
        player->target.to_send = false;
        return;
    }
    if (errno != EAGAIN)
        print_error_system("message.c: msgsnd");
}


void    pick_target(int msg_id, t_player *player) {
    if (player->target.team_id != EMPTY_CELL) return; // will be reset on lost target

    if (!receive_target(msg_id, player->team_id, &player->target))
        return;
    printf("Received target from team %d at (%zu, %zu)\n", player->team_id, player->target.x, player->target.y);
    player->target.to_send = false;
}


static void reset_target(t_target *target) {
    target->team_id = EMPTY_CELL;
    target->x = 0;
    target->y = 0;
    target->to_send = false;
}


void    track_target(t_map *map, t_player *player) {
    if (!map || !player || player->target.team_id == EMPTY_CELL) return;

    t_target    *target = &player->target;
    size_t      x = target->x;
    size_t      y = target->y;

    if (map->cells[y][x] == target->team_id)
        return;

    if ((y > 0) && map->cells[y - 1][x] == target->team_id)
        target->y = (y - 1);
    else if (((x + 1) < MAP_WIDTH )&& map->cells[y][x + 1] == target->team_id)
        target->x = (x + 1);
    else if (((y + 1) < MAP_HEIGHT) && map->cells[y + 1][x] == target->team_id)
        target->y = (y + 1);
    else if (((x > 0) && map->cells[y][x - 1] == target->team_id))
        target->x = (x - 1);
    else
        reset_target(target);
}
#include "../../../inc/ipc.h"
#include "../../../inc/player.h"

static bool is_valid_cell(int x, int y) {
    return (x >= 0 && x < MAP_WIDTH && y >= 0 && y < MAP_HEIGHT);
}

static  bool is_cell_empty(t_ipc *ipc, int x, int y) {
    return (ipc->s_map->cells[y][x] == EMPTY_CELL);
}

static void move_player_unsafe(t_ipc *ipc, t_player *player, int dx, int dy) {

    int new_x = ((int)player->x + dx);
    int new_y = ((int)player->y + dy);

    if (!is_valid_cell(new_x, new_y) || !is_cell_empty(ipc, new_x, new_y)) {
        return ;
    }

    ipc->s_map->cells[player->y][player->x] = EMPTY_CELL;

    player->x = new_x;
    player->y = new_y;

    ipc->s_map->cells[new_y][new_x] = player->team_id;
}

static  void    move_up_unsafe(t_ipc *ipc, t_player *player) {
    move_player_unsafe(ipc, player, 0, -1);
}

static  void    move_down_unsafe(t_ipc *ipc, t_player *player) {
    move_player_unsafe(ipc, player, 0, 1);
}

static  void    move_left_unsafe(t_ipc *ipc, t_player *player) {
    move_player_unsafe(ipc, player, -1, 0);
}

static  void    move_right_unsafe(t_ipc *ipc, t_player *player) {
    move_player_unsafe(ipc, player, 1, 0);
}


void    rush_player_unsafe(t_ipc *ipc, t_player *player, e_bfs_direction dir) {
    if (!ipc || !player) return;

    switch (dir) {
        case BFS_DIR_UP:
            move_up_unsafe(ipc, player);
            break;
        case BFS_DIR_DOWN:
            move_down_unsafe(ipc, player);
            break;
        case BFS_DIR_LEFT:
            move_left_unsafe(ipc, player);
            break;
        case BFS_DIR_RIGHT:
            move_right_unsafe(ipc, player);
            break;
        default:
            break;
    }
}
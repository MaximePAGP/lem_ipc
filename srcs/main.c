#include "ipc.h"
#include "game_logic.h"
#include "player.h"
#include "utils.h"
#include "bfs.h"
#include "message.h"

#include <stdlib.h>
#include <string.h>

volatile sig_atomic_t   G_IS_RUNNING = 1;


static void set_ipc_defaults(t_ipc *ipc) {
    ipc->shm_key = -1;
    ipc->sem_key = -1;
    ipc->msg_key = -1;
    ipc->shm_id = -1;
    ipc->sem_id = -1;
    ipc->msg_id = -1;
    ipc->s_map = NULL;
    memset(&ipc->player, 0, sizeof(t_player));
    ipc->player.target.from_msg = false;
}


int main(int argc, char **argv) {
    t_ipc   ipc = {0};
    int     team_id;

    set_ipc_defaults(&ipc);
    team_id = handle_args(argc, argv);
    init_signals();
    init_random();
    init_ipc(&ipc);

    if (!add_player_safe(&ipc, team_id)) {
        clean_ipc_safe(&ipc);
        return (EXIT_FAILURE);
    }

    wait_for_game_start_safe(&ipc);

    while (G_IS_RUNNING) {
        sem_lock(ipc.sem_id);

        if (is_dead_unsafe(&ipc, &ipc.player)) {
            remove_player_unsafe(&ipc);
            sem_unlock(ipc.sem_id);
            print_msg(STDOUT_FILENO, "You were catched!\n");
            break;
        }

        if (check_game_over_unsafe(&ipc)) {
            sem_unlock(ipc.sem_id);
            announce_end_status(ipc.s_map->winner_team_id, ipc.player.team_id);
            break;
        }

        track_target(ipc.s_map, &ipc.player);
        pick_target(ipc.msg_id, &ipc.player);
        rush_player_unsafe(&ipc, &ipc.player, bfs_unsafe(&ipc));
        send_target(ipc.msg_id, &ipc.player);
        display_map_unsafe(&ipc);
        
        sem_unlock(ipc.sem_id);
        usleep((EIGTH_MS + random_range(FIVE_MS)));
    }

    remove_player_safe(&ipc);
    clean_ipc_safe(&ipc);
    return (EXIT_SUCCESS);
}

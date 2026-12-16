#ifndef IPC_H
#define IPC_H

# include <sys/types.h>
# include <sys/shm.h>
# include <sys/sem.h>
# include <sys/msg.h>
# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>
# include <stdbool.h>
# include <signal.h>

    #ifndef MAP_WIDTH
        #define MAP_WIDTH 9
    #endif


    #ifndef MAP_HEIGHT
        #define MAP_HEIGHT 9
    #endif


    #ifndef EIGTH_MS
        #define EIGTH_MS 800000 // 0,8s
    #endif


    #ifndef FIVE_MS
        #define FIVE_MS 500000 // 0,5s
    #endif

    #ifndef EMPTY_CELL
        #define EMPTY_CELL 0
    #endif


typedef struct s_map {
    int         cells[MAP_HEIGHT][MAP_WIDTH];
    bool        is_game_over;
    int         winner_team_id;
    bool        is_game_started;
}   t_map;


typedef struct  s_target {
    int     team_id;
    size_t  x;
    size_t  y;
    bool    from_msg;
    bool    is_sent;    // already sent to the team, don't send it again
}   t_target;


typedef struct  s_message {
    long        mtype;
    t_target    target;
}   t_message;


typedef struct  s_player {
    size_t      x;
    size_t      y;
    int         team_id;
    pid_t       pid;
    t_target    target;
}   t_player;


typedef struct  s_ipc {
    key_t               shm_key;
    key_t               sem_key;
    key_t               msg_key;
    int                 shm_id;
    int                 sem_id;
    int                 msg_id;
    t_map               *s_map;
    t_player            player;
}   t_ipc;


extern volatile sig_atomic_t G_IS_RUNNING;

void    init_ipc(t_ipc *ipc);
void    clean_ipc_safe(t_ipc *ipc);

#endif

#ifndef BFS_H
#define BFS_H

# include "ipc.h"

typedef enum {
    BFS_DIR_INIT = -1,
    BFS_DIR_UP,
    BFS_DIR_RIGHT,
    BFS_DIR_DOWN,
    BFS_DIR_LEFT,
} e_bfs_direction;

typedef struct s_bfs_node {
    size_t          x;
    size_t          y;
    size_t          distance;
    bool            visited;
    int             cell;
    e_bfs_direction dir;
} t_bfs_node;


typedef struct s_bfs_queue {
    struct s_bfs_node *nodes[MAP_HEIGHT * MAP_WIDTH];
    size_t  front;
    size_t  back;
} t_bfs_queue;


typedef struct s_bfs_graph {
    t_bfs_node  nodes[MAP_HEIGHT][MAP_WIDTH];
    t_bfs_node  *closest_enemy;
    t_bfs_node  *closest_ally;
    t_bfs_queue queue;
} t_bfs_graph;


e_bfs_direction bfs_unsafe(t_ipc *ipc, t_player *player, t_map *map);


#endif

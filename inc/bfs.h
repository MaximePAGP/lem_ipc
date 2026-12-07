#ifndef BFS_H
#define BFS_H

# include "ipc.h"

typedef struct s_bfs_node {
    size_t  x;
    size_t  y;
    size_t  distance;
    bool    visited;
} t_bfs_node;


typedef struct s_bfs_queue {
    struct s_bfs_node nodes[MAP_HEIGHT * MAP_WIDTH];
    size_t  front;
    size_t  back;
} t_bfs_queue;


typedef struct s_bfs_graph {
    t_bfs_node  nodes[MAP_HEIGHT][MAP_WIDTH];
    t_bfs_queue queue;
} t_bfs_graph;

#endif

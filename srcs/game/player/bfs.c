#include "../../../inc/bfs.h"

void    init_bfs_graph(t_bfs_graph *graph) {
    for (size_t y = 0; y < MAP_HEIGHT; y++) {
        for (size_t x = 0; x < MAP_WIDTH; x++) {
            graph->nodes[y][x].x = x;
            graph->nodes[y][x].y = y;
            graph->nodes[y][x].distance = 0;
            graph->nodes[y][x].visited = false;
            graph->nodes[y][x].dir = BFS_DIR_INIT;
        }
    }
    graph->queue.front = 0;
    graph->queue.back = 0;
}



e_bfs_direction bfs(t_player *player, t_map *map) {
    t_bfs_graph graph = {0};
    e_bfs_direction direction = BFS_DIR_INIT;
    init_bfs_graph(&graph);

    (void)player;
    (void)map;

    return (direction);
}
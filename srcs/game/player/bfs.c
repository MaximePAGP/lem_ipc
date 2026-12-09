#include "../../../inc/bfs.h"
#include "../../../inc/game_logic.h"


// is_dead_unsafe

static    void    init_graph_unsafe(t_bfs_graph *graph, t_map *map) {
    for (size_t y = 0; y < MAP_HEIGHT; y++) {
        for (size_t x = 0; x < MAP_WIDTH; x++) {
            graph->nodes[y][x].x = x;
            graph->nodes[y][x].y = y;
            graph->nodes[y][x].distance = 0;
            graph->nodes[y][x].visited = false;
            graph->nodes[y][x].dir = BFS_DIR_INIT;
            graph->nodes[y][x].cell = map->cells[y][x];
        }
    }
    graph->queue.front = 0;
    graph->queue.back = 0;
}


  bool    is_empty(t_bfs_queue *queue) {
    return (queue->front == queue->back);
}    


  void    push(t_bfs_queue *queue, t_bfs_node node) {
    queue->nodes[queue->back] = node;
    queue->back = (queue->back + 1);
}


  t_bfs_node  pop(t_bfs_queue *queue) {
    t_bfs_node  node = queue->nodes[queue->front];

    queue->front = (queue->front + 1);
    return (node);
}


e_bfs_direction bfs_unsafe(t_player *player, t_map *map) {
    t_bfs_graph     graph = {0};
    e_bfs_direction direction = BFS_DIR_INIT;
    t_bfs_node      *start_node = &graph.nodes[player->y][player->x];

    init_graph_unsafe(&graph, map);



    (void)player;
    (void)map;
    (void)start_node;

    return (direction);
}
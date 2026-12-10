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
    graph->closest_enemy = NULL;
    graph->closest_ally = NULL;
}


static  bool    is_empty(t_bfs_queue *queue) {
    return (queue->front == queue->back);
}    


static  void    push(t_bfs_queue *queue, t_bfs_node *node, e_bfs_direction dir) {
    if (!queue || !node || node->visited) return;

    queue->nodes[queue->back] = *node;
    node->visited = true;
    node->dir = dir;
    queue->back = (queue->back + 1);
}


static  t_bfs_node  *pop(t_bfs_queue *queue) {
    t_bfs_node  *node = &queue->nodes[queue->front];

    queue->front = (queue->front + 1);
    return (node);
}


static    void    assign_direction(t_bfs_node *node, e_bfs_direction dir) {
    if (!node) return;
    
    if (dir % 2 == 0) { // UP DOWN
        if (dir == BFS_DIR_UP)
            node->dir = BFS_DIR_UP;
        else if (dir == BFS_DIR_DOWN)
            node->dir = BFS_DIR_DOWN;
    } else { // LEFT RIGHT
        if (dir == BFS_DIR_LEFT)
            node->dir = BFS_DIR_LEFT;
        else if (dir == BFS_DIR_RIGHT)
            node->dir = BFS_DIR_RIGHT;
    }
}

static    void    push_edge(t_bfs_graph *graph, t_bfs_node *curr_node, e_bfs_direction dir) {
    if (!graph || !curr_node) return;

    t_bfs_node  *node = &graph->nodes[curr_node->y][curr_node->x];
    int y = 0;
    int x = 0;

    if (dir % 2 == 0) { // UP DOWN
        if (dir == BFS_DIR_UP && node->y > 0)
            y--;
        else if (dir == BFS_DIR_DOWN && (node->y + 1) < MAP_HEIGHT)
            y++;
    } else { // LEFT RIGHT
        if (dir == BFS_DIR_LEFT && node->x > 0)
            x--;
        else if (dir == BFS_DIR_RIGHT && (node->x + 1) < MAP_WIDTH)
            x++;
    }
    
    if (!(&graph->nodes[node->y + y][node->x + x])->visited) printf("Pushed node: (y:%zu , x:%zu), direction: %d\n", node->y + y + 1, node->x + x + 1, dir);
    
    if (graph->nodes[node->y + y][node->x + x].visited) return;

    graph->nodes[node->y + y][node->x + x].distance = (node->distance + 1);
    push(&graph->queue, &graph->nodes[node->y + y][node->x + x], dir);
}


e_bfs_direction bfs_unsafe(t_player *player, t_map *map) {
    t_bfs_graph     graph = {0};
    e_bfs_direction direction = BFS_DIR_INIT;
    t_bfs_node      *curr_node = &graph.nodes[player->y][player->x];

    init_graph_unsafe(&graph, map);

    push(&graph.queue, curr_node, BFS_DIR_INIT);

    while (!is_empty(&graph.queue)) {
        curr_node = pop(&graph.queue);
        printf("Current node: (y:%zu , x:%zu), distance: %zu\n", curr_node->y + 1, curr_node->x + 1, curr_node->distance);
        for (size_t dir = 0; dir < 4; dir++) {
            assign_direction(curr_node, dir);
            push_edge(&graph, curr_node, dir);
        }
    }

    (void)player;
    (void)map;
    (void)curr_node;

    return (direction);
}
#include "../../../inc/bfs.h"
#include "../../../inc/game_logic.h"
#include "../../../inc/player.h"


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
}


static  bool    is_empty(t_bfs_queue *queue) {
    return (queue->front == queue->back);
}    


static bool has_find_closest_player(t_bfs_graph *graph) {
    return (graph->closest_enemy != NULL);
}


static  void    push(t_bfs_queue *queue, t_bfs_node *node, e_bfs_direction dir) {
    if (!queue || !node || node->visited) return;

    queue->nodes[queue->back] = node;
    node->visited = true;
    node->dir = dir;
    queue->back = (queue->back + 1);
}


static  t_bfs_node  *pop(t_bfs_queue *queue) {
    t_bfs_node  *node = queue->nodes[queue->front];

    queue->front = (queue->front + 1);
    return (node);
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
        
    if (graph->nodes[node->y + y][node->x + x].visited) return;

    e_bfs_direction first_step = (node->dir == BFS_DIR_INIT) ? dir : node->dir;

    graph->nodes[node->y + y][node->x + x].distance = (node->distance + 1);
    push(&graph->queue, &graph->nodes[node->y + y][node->x + x], first_step);
}


static  void    assign_target(t_player *player, t_bfs_node *node) {
    if (!player || !node || player->target.team_id != EMPTY_CELL) return;

    player->target.to_send = true;
    player->target.x = node->x;
    player->target.y = node->y;
    player->target.team_id = node->cell;
}

static   void    assign_closest_player(t_bfs_graph *graph, t_bfs_node *node, t_player *player) {
    if (!graph || !node) return;

    if (node->cell == EMPTY_CELL || node->distance == 0) return;
    
    if (node->cell == player->team_id) return;

    if (!graph->closest_enemy && player->target.team_id == EMPTY_CELL) {
        graph->closest_enemy = node;
        assign_target(player, node);
    }

    if (!graph->closest_enemy && player->target.team_id != EMPTY_CELL) {
        if (node->cell == player->target.team_id && node->x == player->target.x && node->y == player->target.y) {
            graph->closest_enemy = node;
            assign_target(player, node);
        }
    }
}


static void set_fake_player(t_player *fake_player, size_t x, size_t y, int team_id, pid_t pid) {
    fake_player->x = x;
    fake_player->y = y;
    fake_player->team_id = team_id;
    fake_player->pid = pid;
}


e_bfs_direction bfs_unsafe(t_ipc *ipc) {
    t_player        fake_player = {0};
    t_bfs_graph     graph = {0};
    t_map          *map = ipc->s_map;
    t_player       *player = &ipc->player;
    t_bfs_node      *curr_node = &graph.nodes[player->y][player->x];

    init_graph_unsafe(&graph, map);
    push(&graph.queue, curr_node, BFS_DIR_INIT);

    while (!is_empty(&graph.queue) && !has_find_closest_player(&graph)) {
        curr_node = pop(&graph.queue);
        assign_closest_player(&graph, curr_node, player);
        
        set_fake_player(&fake_player, curr_node->x, curr_node->y, player->team_id, player->pid);

        if ((curr_node->cell != EMPTY_CELL && curr_node->distance != 0) ||
            is_dead_unsafe(ipc, &fake_player)) {
            continue;
        }

        for (size_t dir = 0; dir < 4; dir++) {
            push_edge(&graph, curr_node, dir);
        }
    }

    if (!graph.closest_enemy)
        return (BFS_DIR_INIT);

    return (graph.closest_enemy->dir);
}
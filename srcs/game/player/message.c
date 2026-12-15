#include "../../../inc/ipc.h"
#include "../../../inc/player.h"
#include "../../../inc/message.h"


void    init_message_queue(t_message_queue *queue) {
    if (!queue) return;

    queue->front = 0;
    queue->back = 0;
}


bool    is_empty(t_message_queue *queue) {
    return (queue->front == queue->back);
}    

static  void    push(t_bfs_queue *queue, t_bfs_node *node, e_bfs_direction dir) {
    if (!queue || !node || node->visited) return;

    queue->nodes[queue->back] = node;
    node->visited = true;
    node->dir = dir;
    queue->back = (queue->back + 1);
}


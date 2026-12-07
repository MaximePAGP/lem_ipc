#include "../../../inc/ipc.h"
#include "../../../inc/game_logic.h"
#include "../../../inc/utils.h"

static int  find_winner_team(const t_map *map) {
    int winner_team_id = EMPTY_CELL;
  
    for (size_t x = 0; x < MAP_WIDTH; x++) {
        for (size_t y = 0; y < MAP_HEIGHT; y++) {
            if (map->cells[y][x] != EMPTY_CELL) {
                if (winner_team_id != map->cells[y][x] && winner_team_id != EMPTY_CELL) {
                    return (-1); 
                }
                winner_team_id = map->cells[y][x];
            }
        }        
    }

    return (winner_team_id);
}


/*
* @details the game is over when one team stand fully on the board with no enemies left
*/
bool    check_game_over_unsafe(t_ipc *ipc) {
    t_map   *map = ipc->s_map;

    if (map->is_game_over)
        return (true);

    int winner_team_id = find_winner_team(map);
    if (winner_team_id == -1)
        return (false);

    map->is_game_over = true;
    map->winner_team_id = winner_team_id;
    
    return (true);
}


void    announce_end_status(int winner_team_id, int team_id) {
    if (winner_team_id == team_id)
        print_msg(STDOUT_FILENO, "You won!\n");
    else if (winner_team_id == EMPTY_CELL)
        print_msg(STDOUT_FILENO, "Draw!\n");
    else
        print_msg(STDOUT_FILENO, "You lost!\n");
}

#include "game.h"
#include "player.h"
#include "map.h"

void Game_Increase_Floor(Game *g)
{
    g->floor++;
    Map_Generate(&g->map);
    Player_Init(&g->player, 1, 1);
}
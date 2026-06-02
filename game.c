#include <stdlib.h>

#include "game.h"
#include "player.h"
#include "map.h"

void Game_Increase_Floor(Game *g)
{
    g->floor++;
    Map_Generate(&g->map);
    Player_Place(&g->player, 1, 1);
}

void Game_Pickup_Coin(Game *g, int x, int y)
{
    if (g->map.mapData[y][x] != COIN)
    {
        return;
    }

    int val = 1 + rand() % 9;
    g->player.gold += val;

    g->map.mapData[y][x] = FLOOR;
}

void Game_Pickup_Health(Game *g, int x, int y)
{
    if (g->map.mapData[y][x] != HEALTH)
        return;
    if (g->player.health == 100)
        return;

    int val = 25;
    g->player.health += val;

    if (g->player.health > 100)
        g->player.health = 100;

    g->map.mapData[y][x] = FLOOR;
}
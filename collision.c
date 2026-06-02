#include "collision.h"
#include "player.h"
#include "map.h"
#include "game.h"


void Col_Check_Player(Game *g)
{
    switch (g->map.mapData[g->player.y][g->player.x])
    {
        case WALL:
            Player_Invalid_Move(&g->player);
            break;
        case STAIR:
            Game_Increase_Floor(g);
            break;
        case COIN:
            Game_Pickup_Coin(g, g->player.x, g->player.y);
            break;
        case HEALTH:
            Game_Pickup_Health(g, g->player.x, g->player.y);
            break;

    }
}
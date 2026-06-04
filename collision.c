#include <stdio.h>
#include "collision.h"
#include "player.h"
#include "enemy.h"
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

void Col_Check_Combat(Game *g)
{
    for(int i = 0; i < MAX_ENEMIES; i++)
    {
        if(g->enemies[i].x == g->player.x && g->enemies[i].y == g->player.y)
        {
            g->current_enemy = &g->enemies[i];
            Game_State_Change(g, GS_COMBAT);
            break;
        }
    }
}
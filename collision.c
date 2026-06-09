#include <stdio.h>
#include "collision.h"
#include "player.h"
#include "enemy.h"
#include "map.h"
#include "game.h"
#include "gamestate.h"


int Col_Check_Player(Game *g)
{
    switch (g->map.mapData[g->player.y][g->player.x])
    {
        case WALL:
            Player_Invalid_Move(&g->player);
            return 0;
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
        case MERCHANT:
            Game_Interact_Merchant(g, g->player.x, g->player.y);
    }
    return 1;
}

void Col_Check_Enemies(Game *g)
{
    for (int i = 0; i < g->enemy_count; i++)
    {
        Enemy *e = &g->enemies[i];

        if (g->map.mapData[e->y][e->x] == WALL)
        {
            Enemy_Invalid_Move(e);
        }
    }
}

void Col_Check_Combat(Game *g)
{
    for(int i = 0; i < MAX_ENEMIES; i++)
    {
        if(g->enemies[i].x == g->player.x && g->enemies[i].y == g->player.y)
        {
            g->current_enemy = &g->enemies[i];
            Gamestate_Change(g, GS_COMBAT);
            break;
        }
    }
}
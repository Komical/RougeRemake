#ifndef GAME_H
#define GAME_H

#include "player.h"
#include "map.h"

typedef enum
{
    GS_MAIN_MENU,
    GS_MAP,
    GS_COMBAT
} GameState;

typedef struct
{
    GameState state;
    Player player;
    Map map;

    int  floor;
    bool redraw;

} Game;

void Game_Increase_Floor(Game *g);
void Game_Pickup_Coin(Game *g, int x, int y);
void Game_Pickup_Health(Game *g, int x, int y);

#endif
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

    bool redraw;

} Game;

#endif
#ifndef SCREEN_H
#define SCREEN_H

#include "screen.h"
#include "player.h"
#include "map.h"
#include "game.h"
#include "enemy.h"
#include "colors.h"

void Screen_Render(Game *g);
void Screen_Render_Main_Menu(Game *g);
void Screen_Render_Map(Game *g);
void Screen_Render_Combat(Game *g);

void Screen_Render_Win(Game *g);
void Screen_Render_Lose(Game *g);

#endif 
#ifndef GAMESTATE_H
#define GAMESTATE_H

#include "gamestate.h"
#include "game.h"
#include "input.h"
#include "player.h"
#include "enemy.h"
#include "screen.h"
#include "map.h"
#include "collision.h"
#include "colors.h"

//Keys
#define KEY_ESC 27

void Mark_Visited(Game *g);
void Gamestate_Map(Game *g, char input);

void Gamestate_Main_Menu(Game *g, char input);

void Gamestate_Display_Next_Turn(Game *g, int type);
void Gamestate_Display_Current_Turn(Game *g, int type);
void Gamestate_Enter_Combat(Game *g);
void Gamestate_Combat(Game *g, char input);

void Gamestate_Win(Game *g, int input);
void Gamestate_Lose(Game *g, int input);

void Gamestate_Change(Game *g, int state);

#endif
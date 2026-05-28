#ifndef SCREEN_H
#define SCREEN_H

#include "screen.h"
#include "player.h"
#include "map.h"
#include "colors.h"

void Screen_Render(Player *p, Map *m);
void Screen_Set_Msg(char *msg);


#endif 
#include "collision.h"
#include "player.h"
#include "map.h"


void Col_Check_Player(Player *p, Map *m)
{
    switch (m->mapData[p->y][p->x])
    {
        case WALL:
            Player_Invalid_Move(p);
            break;
    }
}
#include "player.h"

// spawn player
void Player_Init(Player *p, int x, int y)
{
    p->x = x;
    p->y = y;
}

// move player
void Player_Move(Player *p, int dx, int dy)
{
    p->prev_x = p->x;
    p->prev_y = p->y;
    p->x += dx;
    p->y += dy;
}
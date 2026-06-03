#include "player.h"

// spawn player at start of game, init vars in struct
Player Player_Init()
{
    Player p;
    p.gold = 0;
    p.xp = 0;
    p.strength = 1;
    p.health = 25;

    return p;
}

// put player at x and y
void Player_Place(Player *p, int x, int y)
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

// used for collision checks
void Player_Invalid_Move(Player *p)
{
    p->x = p->prev_x;
    p->y = p->prev_y;
}

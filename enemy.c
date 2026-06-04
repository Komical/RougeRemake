#include "enemy.h"

// spawn Enemy at start of game, init vars in struct
Enemy Enemy_Spawn(int x, int y)
{
    Enemy e;
    e.x = x;
    e.y = y;
    e.prev_x = x;
    e.prev_y = y;

    e.health = 100;
    e.max_health = 100;

    return e;
}

void Enemy_Death(Enemy *e)
{
    e->x = -1;
    e->y = -1;
    e->prev_x = -1;
    e->prev_y = -1;
    e->symbol = '?';
}

// put Enemy at x and y
void Enemy_Place(Enemy *e, int x, int y)
{
    e->x = x;
    e->y = y;
}

// move Enemy
void Enemy_Move(Enemy *e, int dx, int dy)
{
    e->prev_x = e->x;
    e->prev_y = e->y;
    e->x += dx;
    e->y += dy;
}

// used for collision checks
void Enemy_Invalid_Move(Enemy *e)
{
    e->x = e->prev_x;
    e->y = e->prev_y;
}
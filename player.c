#include "player.h"

// spawn player at start of game, init vars in struct
Player Player_Init()
{
    Player p;

    p.level = 0;
    p.xp = 0;
    p.max_xp = 10;

    p.strength = 5;

    p.health = 50;
    p.max_health = 100;

    p.defense = 0;
    p.gold = 0;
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

void Player_Gain_Health(Player *p, int amt)
{
    p->health += amt;

    if (p->health > p->max_health)
        p->health = p->max_health;
}

void Player_Level_Up(Player *p)
{
    p->level += 1;
    p->strength += 5;

    p->health += 25;
    p->max_health += 25;

    p->xp = p->xp % p->max_xp;
}

int Player_Gain_Xp(Player *p, int amt)
{
    p->xp += amt;

    if (p->xp >= p->max_xp)
    {
        Player_Level_Up(p);
        return 1;
    }
    else
        return 0;
}
#include <string.h>

#include "enemy.h"

const int pattern_wizard[8] = {SCALE, DEF, ATK, SCALE, DEF, ATK, SCALE, ATK};
const int pattern_spider[8] = {ATK, ATK, ATK, DEF, ATK, ATK, ATK, SCALE};
const int pattern_skull[8]  = {DEF, ATK, SCALE, DEF, ATK, SCALE, ATK, SCALE};

// spawn Enemy at start of game, init vars in struct
Enemy Enemy_Spawn(int x, int y, int type)
{
    Enemy e;
    e.x = x;
    e.y = y;
    e.prev_x = x;
    e.prev_y = y;
    e.current_turn = 0;
    e.num_turn = 0;

    switch(type)
    {
        case ENEMY_WIZARD: // low health, low atk, high scale
            strcpy(e.name, "WIZARD");
            e.type = ENEMY_WIZARD;      
            e.symbol = 'W';

            e.health = 20;
            e.max_health = 20;
            e.strength = 5;
            e.scale = 10;
            
            for(int i = 0; i <= PATTERN_SIZE-1; i++)
            {
                e.turn_pattern[i] = pattern_wizard[i];
            }

            break;
        
        case ENEMY_SPIDER: // low health, high atk, low scale
            strcpy(e.name, "SPIDER");
            e.type = ENEMY_SPIDER;
            e.symbol = 'S';

            e.health = 10;
            e.max_health = 10;
            e.strength = 10;
            e.scale = 2;

            for(int i = 0; i <= PATTERN_SIZE-1; i++)
            {
                e.turn_pattern[i] = pattern_spider[i];
            }

            break;

        case ENEMY_SKULL: // med health, med atk, med scale
            strcpy(e.name, "SKULL");
            e.type = ENEMY_SKULL;
            e.symbol = 'I'; 

            e.health = 30;
            e.max_health = 30;
            e.strength = 5;
            e.scale = 5;

            for(int i = 0; i <= PATTERN_SIZE-1; i++)
            {
                e.turn_pattern[i] = pattern_skull[i];
            }

            break; 
    }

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
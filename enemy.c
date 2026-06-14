#include <string.h>

#include "enemy.h"

// Floor 1 - 3
const int pattern_spider[8] = {ATK, ATK, ATK, DEF, ATK, ATK, ATK, SCALE};
const int pattern_skull[8]  = {DEF, ATK, SCALE, DEF, ATK, SCALE, ATK, DEF};
const int pattern_goblin[8] = {SCALE, ATK, SCALE, ATK, SCALE, ATK, SCALE, DEF};
// floor 4 - 6
const int pattern_wolf[8]   = {ATK, ATK, DEF, ATK, ATK, ATK, DEF, SCALE};
const int pattern_knight[8] = {ATK, ATK, SCALE, DEF, DEF, ATK, DEF, SCALE};
const int pattern_tanker[8] = {SCALE, SCALE, SCALE, SCALE, SCALE, DEF, DEF, ATK};
// floor 7 - 10
const int pattern_assassin[8] = {ATK, ATK, DEF, ATK, ATK, ATK, DEF, SCALE};
const int pattern_paladin[8]  = {SCALE, SCALE, DEF, ATK, SCALE, SCALE, DEF, ATK};
const int pattern_wizard[8]   = {SCALE, DEF, ATK, SCALE, DEF, ATK, SCALE, ATK};

// spawn Enemy at start of game, init vars in struct
Enemy Enemy_Spawn(int x, int y, int floor, EnemyType type)
{
    floor -= 1;
    Enemy e = {0};
    e.x = x;
    e.y = y;
    e.prev_x = x;
    e.prev_y = y;

    switch(type)
    {
        // Floor 1 - 3
        case ENEMY_SPIDER: // low health, high atk, low scale
            strcpy(e.name, "SPIDER");
            e.type = ENEMY_SPIDER;
            e.symbol = 'S';

            e.health = 15 + (25 * floor);
            e.max_health = e.health;
            e.strength = 10 + (5 * floor);
            e.scale = 5 + floor * 2;

            for(int i = 0; i <= PATTERN_SIZE-1; i++)
            {
                e.turn_pattern[i] = pattern_spider[i];
            }

            break;

        case ENEMY_SKULL: // med health, med atk, med scale
            strcpy(e.name, "SKULL");
            e.type = ENEMY_SKULL;
            e.symbol = 'I'; 

            e.health = 30 + (30 * floor);
            e.max_health = e.health;
            e.strength = 5 + (3 * floor);
            e.scale = 2 + (2 * floor);

            for(int i = 0; i <= PATTERN_SIZE-1; i++)
            {
                e.turn_pattern[i] = pattern_skull[i];
            }

            break;
            
        case ENEMY_GOBLIN: // charge up atks like wizard
            strcpy(e.name, "GOBLINO");
            e.type = ENEMY_GOBLIN;
            e.symbol = 'G'; 

            e.health = 50 + (30 * floor);
            e.max_health = e.health;
            e.strength = 0 + floor;
            e.scale = 2 + floor;

            for(int i = 0; i <= PATTERN_SIZE-1; i++)
            {
                e.turn_pattern[i] = pattern_goblin[i];
            }

            break;

        // floor 4 - 6 // player 200 hp 50 str
        case ENEMY_WOLF: // frontloader, like spider
            strcpy(e.name, "WOLF");
            e.type = ENEMY_WOLF;
            e.symbol = 'w'; 

            e.health = 250 + ((floor - 3) * 50);
            e.max_health = e.health;
            e.strength = 50 + ((floor - 3) * 25);
            e.scale = 15 + ((floor - 3) * 10);

            for(int i = 0; i <= PATTERN_SIZE-1; i++)
            {
                e.turn_pattern[i] = pattern_wolf[i];
            }

            break;
        case ENEMY_KNIGHT: // med, like skull
            strcpy(e.name, "KNIGHT");
            e.type = ENEMY_KNIGHT;
            e.symbol = 'K'; 

            e.health = 300 + ((floor - 3) * 50);
            e.max_health = e.health;
            e.strength = 25 + ((floor - 3) * 20);
            e.scale = 10 + ((floor - 3) * 10);

            for(int i = 0; i <= PATTERN_SIZE-1; i++)
            {
                e.turn_pattern[i] = pattern_knight[i];
            }

            break;
        case ENEMY_TANKER: // very high health, alot of buff, big atk turn 8
            strcpy(e.name, "TANKER");
            e.type = ENEMY_TANKER;
            e.symbol = 'T';

            e.health = 525 + ((floor - 3) * 125);
            e.max_health = e.health;
            e.strength = 0;
            e.scale = 50 + ((floor - 3) * 30);

            for(int i = 0; i <= PATTERN_SIZE-1; i++)
            {
                e.turn_pattern[i] = pattern_tanker[i];
            }

            break;

        // floor 7 - 10 - keep in mind, player str = 200, 450 hp
        case ENEMY_ASSASSIN: // front loader
            strcpy(e.name, "ASSASSIN");
            e.type = ENEMY_ASSASSIN;
            e.symbol = 'A'; 

            e.health = 750 + ((floor - 6) * 150);
            e.max_health = e.health;
            e.strength = 150 + ((floor - 6) * 50);
            e.scale = 50 + ((floor - 6) * 25);

            for(int i = 0; i <= PATTERN_SIZE-1; i++)
            {
                e.turn_pattern[i] = pattern_assassin[i];
            }

            break;
        case ENEMY_PALADIN: // maybe heal
            strcpy(e.name, "PALADIN");
            e.type = ENEMY_PALADIN;
            e.symbol = 'P'; 

            e.health = 1450 + ((floor - 6) * 300);
            e.max_health = e.health;
            e.strength = 100 + ((floor - 6) * 50);
            e.scale = 75 + ((floor - 6) * 25);

            for(int i = 0; i <= PATTERN_SIZE-1; i++)
            {
                e.turn_pattern[i] = pattern_paladin[i];
            }

            break;
        case ENEMY_WIZARD: // low health, low atk, high scale
            strcpy(e.name, "WIZARD");
            e.type = ENEMY_WIZARD;      
            e.symbol = 'W';

            e.health = 750 + ((floor - 6) * 250);
            e.max_health = e.health;
            e.strength = 25 + ((floor - 6) * 25);
            e.scale = 150 + ((floor - 6) * 50);
            
            for(int i = 0; i <= PATTERN_SIZE-1; i++)
            {
                e.turn_pattern[i] = pattern_wizard[i];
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

void Enemy_Impatient(Enemy *e)
// prevents inf scaling
{
    e->strength *= 2;
} 
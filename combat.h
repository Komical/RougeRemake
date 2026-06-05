#ifndef COMBAT_H
#define COMBAT_H

#include "game.h"
#include "player.h"
#include "enemy.h"

typedef struct
{
    Player *player;

    Enemy *enemy
    int enemy_count;

    int enemy_next_turn;
    char msg[128];

} Combat;

void Combat_Init();
void Combat_Player_turn(int move);
void Combat_Enemy_turn(int move);
void Combat_Check_Combat_State();


#endif
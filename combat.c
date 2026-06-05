#include "combat.h"
#include "game.h"
#include "player.h"
#include "enemy.h"

void Combat_Init()
{

}

void Combat_Player_turn(int move)
// Handles player in combat state
{
    switch(move)
    {
        case '1':
            sprintf(g->msg, "Enemy took 5 dmg");

            break;
        case '2':
            break;
        case '3':
            break;
        case '4':
            break;
    }

    return;
}

void Combat_Enemy_turn(int move)
// Handles enemy in combat state
{
    switch(move)
    {
        case '1':
            break;
        case '2':
            break;
        case '3':
            break;
        case '4':
            break;
    }

    return;
}

void Combat_Check_Combat_State()
// checks for key events: enemy health = 0
{
    
}
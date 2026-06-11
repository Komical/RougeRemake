#ifndef GAME_H
#define GAME_H

#include "player.h"
#include "map.h"
#include "enemy.h"
#include "messagelog.h"

#define MAX_FLOOR 11

#define MAX_ENEMIES 16

typedef enum
{
    GS_MAIN_MENU,
    GS_MAP,
    GS_COMBAT,
    GS_WIN,
    GS_LOSE
} GameState;

typedef struct
{
    int enemies_slain;  //
    int gold_gathered;  //
    int gold_spent;     // 
    int dmg_done;       // 
    int dmg_taken;      //
    int hp_healed;      //
    int turns_taken;    //
    int steps;          //
    int rooms_entered;  //
} GameStats;

typedef struct
{
    GameState state;
    MessageLog msglog;
    Player player;

    Enemy enemies[MAX_ENEMIES];
    int is_enemy[MAP_HEIGHT/ROOM_HEIGHT][MAP_WIDTH/ROOM_WIDTH];
    int enemy_count;
    Enemy *current_enemy;

    Map map;
    int  floor;
    
    char msg_next_turn[MSG_SIZE];

    GameStats stats;
} Game;

void Game_Init(Game *g);
void Game_Increase_Floor(Game *g);
void Game_Pickup_Coin(Game *g, int x, int y);
void Game_Pickup_Health(Game *g, int x, int y);
void Game_Interact_Merchant(Game *g, int x, int y);

void Game_Spawn_Items(Game *g);

void Game_Update_Enemies(Game *g);
void Game_Wipe_Enemies(Game *g);
void Game_Spawn_Enemies(Game *g);

void Game_Enemy_Attack(Game *g);
void Game_Player_Attack(Game *g, int strength);

#endif
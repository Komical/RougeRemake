#include <stdlib.h>
#include <stdio.h>

#include "game.h"
#include "gamestate.h"
#include "messagelog.h"
#include "player.h"
#include "map.h"
#include "enemy.h"
#include "screen.h"

void Game_Increase_Floor(Game *g)
{
    char msgbuffer[MSG_SIZE];
    g->floor++;

    int rem_floor = MAX_FLOOR - g->floor;

    if (g->floor == MAX_FLOOR)
    {
        g->state = GS_WIN;
    }

    Map_Generate(&g->map);
    Game_Spawn_Items(g);

    Game_Wipe_Enemies(g);
    Game_Spawn_Enemies(g);

    Player_Place(&g->player, 1, 1);

    snprintf(msgbuffer, MSG_SIZE, "%d left to go . . .", rem_floor);
    Msg_Add(&g->msglog, msgbuffer);
}

// Player coin collision
void Game_Pickup_Coin(Game *g, int x, int y)
{
    char msgbuffer[MSG_SIZE];
    if (g->map.mapData[y][x] != COIN)
    {
        return;
    }

    int val = 1 + rand() % 10;
    g->player.gold += val;

    g->map.mapData[y][x] = FLOOR;
    snprintf(msgbuffer, MSG_SIZE, C_YELLOW"+%d GOLD"C_RESET, val);
    Msg_Add(&g->msglog, msgbuffer);

    g->stats.gold_gathered += val;
}

// Player health collision
void Game_Pickup_Health(Game *g, int x, int y)
{
    char msgbuffer[MSG_SIZE];
    int heal_val = 5 + (g->floor * 5);

    if (g->map.mapData[y][x] != HEALTH)
        return;
    if (g->player.health == g->player.max_health)
        return;

    Player_Gain_Health(&g->player, heal_val);

    g->map.mapData[y][x] = FLOOR;
    snprintf(msgbuffer, MSG_SIZE, C_GREEN"+%d HEALTH"C_RESET, heal_val);
    Msg_Add(&g->msglog, msgbuffer);

    g->stats.hp_healed += heal_val;
}

// Player Merchant Collision 
void Game_Interact_Merchant(Game *g, int x, int y)
{
    char msgbuffer[MSG_SIZE];
    const int COIN_INCREMENT = 10;
    int prev_gold = g->player.gold;
    int str_gain = 0;
    int gold_spent = 0;

    if (g->map.mapData[y][x] != MERCHANT)
        return;
    if (g->player.gold < COIN_INCREMENT)
    {
        Msg_Add(&g->msglog, C_BLUE"Merchant: Come back when you have some coin, traveller. . ."C_RESET);
        return;
    }

    //calculations
    gold_spent = (g->player.gold/COIN_INCREMENT) * COIN_INCREMENT;

    int chunks = gold_spent/10;
    str_gain = chunks * 3 - 3;

    g->player.gold -= gold_spent;
    g->player.strength += str_gain;

    if(str_gain == 0)
    {
        Msg_Add(&g->msglog, C_BLUE"Merchant: Come back with some real coin next time. . ."C_RESET);
        Msg_Add(&g->msglog, C_BLUE"Merchant: Only 10 gold? Thanks for the donation. . ."C_RESET);
        return;
    }

    Msg_Add(&g->msglog, C_BLUE"Merchant: Pleasure doing business with you. . ."C_RESET);

    snprintf(msgbuffer, MSG_SIZE, "You exchange"C_YELLOW" %d GOLD"C_RESET" for "C_BLUE"%d STRENGTH"C_RESET, gold_spent, str_gain);
    Msg_Add(&g->msglog, msgbuffer);

    g->stats.gold_spent += gold_spent;
}

void Game_Spawn_Items(Game *g)
{
    int do_spawn_obj; // pick whether to spawn an object
    int rooms_height = MAP_HEIGHT / ROOM_HEIGHT;
    int rooms_width  = MAP_WIDTH / ROOM_WIDTH;
    int rooms_max    = rooms_height * rooms_width;
    int start_y      = g->map.start_y; // start room
    int start_x      = g->map.start_x;
    int end_y       = g->map.end_y; // end room
    int end_x       = g->map.end_x;

    // Add random Objects in rooms (enemies, coin, health)
    for (int ry = 0; ry < rooms_height; ry++)
    {
        for (int rx = 0; rx < rooms_width;  rx++)
        {
            // dont spawn in start or end room
            if((ry == start_y && rx == start_x)
                || (ry == end_y && rx == end_x))
                continue;

            // Random Chance for spawning 50%
            do_spawn_obj = rand() % 2;
            if(!g->map.rooms[ry][rx] || !do_spawn_obj)
                continue;

            // Random X
            int random_offset = -2 + rand() % 5;
            int obj_x = ((rx*ROOM_WIDTH)  + ROOM_WIDTH / 2) + random_offset;

            // Random Y
            random_offset = -2 + rand() % 5;
            int obj_y = ((ry*ROOM_HEIGHT) + ROOM_HEIGHT / 2) + random_offset;

            // Spawn random object in the room
            int spawn_obj = rand() % 2;
            switch (spawn_obj)
            {
                case 0: // COIN
                {
                    g->map.mapData[obj_y][obj_x] = COIN;
                    break;
                }
                case 1: // HEALTH
                {
                    g->map.mapData[obj_y][obj_x] = HEALTH;
                    break;
                }
            }
        }
    }
}

void Game_Update_Enemies(Game *g)
// moves enemies toward player if in the same room
{
    if (g->enemy_count == 0)
    {
        return;
    }

    int player_room_x = g->player.x / ROOM_WIDTH;
    int player_room_y = g->player.y / ROOM_HEIGHT;
    int enemy_room_x;
    int enemy_room_y;

    int dist_x; // how far e to p 
    int dist_y; 

    Player *p = &g->player;

    // check if in same room
    for (int i = 0; i < g->enemy_count; i++)
    {   
        Enemy *e = &g->enemies[i]; // if i didnt flag, enemies would run through the wall AND the ghost ? would come after you
        enemy_room_x = e->x / ROOM_WIDTH;
        enemy_room_y = e->y / ROOM_HEIGHT;

        // check if enemy is dead
        if (e->symbol == '?')
            continue;

        // check if in same room
        if(enemy_room_x != player_room_x || 
           enemy_room_y != player_room_y)
        {
            continue;
        }

        // get distance + move enemy toward player
        dist_x = p->x - e->x;
        dist_y = p->y - e->y;

        if(abs(dist_x) == abs(dist_y))
        {
            return;
        }
        else if(abs(dist_x) > abs(dist_y))
        {
            Enemy_Move(e, dist_x > 0 ? 1 : -1, 0);
        }
        else
        {
            Enemy_Move(e, 0, dist_y > 0 ? 1 : -1);
        }
    }
}

void Game_Wipe_Enemies(Game *g)
{
    g->enemy_count = 0;
    for(int i = 0; i < MAX_ENEMIES; i++)
    {
        g->enemies[i].x = -1;
        g->enemies[i].y = -1;
        g->enemies[i].prev_x = -1;
        g->enemies[i].prev_y = -1;
        g->enemies[i].symbol = '?';
    }
}

void Game_Spawn_Enemies(Game *g)
{
    Game_Wipe_Enemies(g);
    int do_spawn_enemy; // pick whether to spawn an object
    int rooms_height = MAP_HEIGHT / ROOM_HEIGHT;
    int rooms_width  = MAP_WIDTH / ROOM_WIDTH;
    int start_y      = g->map.start_y; // start room
    int start_x      = g->map.start_x;
    int end_y        = g->map.end_y; // end room
    int end_x        = g->map.end_x;
    int floor_min_enemies[10] = {1, 2, 3, 3, 4, 4, 4, 5, 5, 5};
    int floor_max_enemies[10] = {1, 2, 4, 4, 5, 5, 6, 6, 7, 7};


    // do_spawn_enemy = 1;

    for (int ry = 0; ry < rooms_height; ry++)
    {
        for (int rx = 0; rx < rooms_width;  rx++)
        {
            // dont spawn in start or end room
            if((ry == start_y && rx == start_x)
                || (ry == end_y && rx == end_x))
                continue;

            // if there isnt a room, dont spawn enemy
            if(!g->map.rooms[ry][rx])
                continue;
            // random chance to spawn or not
            do_spawn_enemy = rand() % 2;
            if(do_spawn_enemy == 0)
                continue;
            // if max enemies, dont spawn anymore
            if (g->enemy_count >= floor_max_enemies[g->floor])
                continue;

            // Random X offset
            int random_offset = -2 + rand() % 5;
            int enemy_x = ((rx*ROOM_WIDTH)  + ROOM_WIDTH / 2) + random_offset;

            // Random Y offset
            random_offset = -2 + rand() % 5;
            int enemy_y = ((ry*ROOM_HEIGHT) + ROOM_HEIGHT / 2) + random_offset;

            // get type
            EnemyType enemy_type;

            if (g->floor <= 3)
            {
                enemy_type = rand() % 3;
            }
            else if (g->floor <= 6)
            {
                enemy_type = ENEMY_WOLF + rand() % 3;
            }
            else
            {
                enemy_type = ENEMY_ASSASSIN + rand() % 3;
            }

            // spawn enemy
            Enemy e = Enemy_Spawn(enemy_x, enemy_y, g->floor, enemy_type);
            
            g->enemies[g->enemy_count] = e;
            g->enemy_count++;
        }
    }
}

void Game_Enemy_Attack(Game *g)
{
    char msgbuffer[MSG_SIZE];

    int dmg_taken = g->current_enemy->strength;

    if (g->player.defense >= dmg_taken)
    {
        g->player.defense -= dmg_taken;
        dmg_taken = 0;
        return;
    }
    else
    {
        dmg_taken -= g->player.defense;
        g->player.defense = 0;
    }

    g->player.health -= dmg_taken;
    g->stats.dmg_taken += dmg_taken;

    snprintf(msgbuffer, MSG_SIZE, "Player took %d "C_RED"DMG"C_RESET, dmg_taken);
    Msg_Add(&g->msglog, msgbuffer);
}

void Game_Player_Attack(Game *g, int strength)
{
    int dmg_taken = strength;

    if (g->current_enemy->defense >= dmg_taken)
    {
        g->current_enemy->defense -= dmg_taken;
        dmg_taken = 0;
    }
    else
    {
        dmg_taken -= g->current_enemy->defense;
        g->current_enemy->defense = 0;
    }

    g->current_enemy->health -= dmg_taken;
    g->stats.dmg_done += dmg_taken;
}

void Game_Init(Game *g)
{
    g->msglog = MessageLog_Init();

    g->stats = (GameStats){0};

    Gamestate_Change(g, GS_MAIN_MENU);
    g->floor = 1;

    Map_Generate(&g->map);
    Game_Spawn_Items(g);

    g->player = Player_Init();
    Player_Place(&g->player, 1, 1);

    g->map.visited[g->player.y / ROOM_HEIGHT][g->player.x / ROOM_WIDTH] = 1;

    Game_Wipe_Enemies(g);
    Game_Spawn_Enemies(g);

    Screen_Render(g);
}
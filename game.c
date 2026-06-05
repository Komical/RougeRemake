#include <stdlib.h>
#include <stdio.h>

#include "game.h"
#include "player.h"
#include "map.h"
#include "enemy.h"
#include "screen.h"

void Game_Player_turn(Game *g, int move)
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

void Game_Enemy_turn(Game*g, int move)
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

void Game_Check_Combat_State(Game *g)
// checks for key events: enemy health = 0
{

}

void Game_Increase_Floor(Game *g)
{
    g->floor++;

    int rem_floor = MAX_FLOOR - g->floor;

    if (g->floor == MAX_FLOOR)
    {
        g->state = GS_WIN;
    }

    Map_Generate(&g->map);
    Game_Spawn_Items(g);
    Game_Spawn_Enemies(g);
    Player_Place(&g->player, 1, 1);
    sprintf(g->msg, "%d left to go . . .", rem_floor);
}

// Player coin collision
void Game_Pickup_Coin(Game *g, int x, int y)
{
    if (g->map.mapData[y][x] != COIN)
    {
        return;
    }

    int val = 1 + rand() % 10;
    g->player.gold += val;

    g->map.mapData[y][x] = FLOOR;
    sprintf(g->msg, "+%d GOLD", val);
}

// Player health collision
void Game_Pickup_Health(Game *g, int x, int y)
{
    if (g->map.mapData[y][x] != HEALTH)
        return;
    if (g->player.health == 100)
        return;

    int val = 25;
    g->player.health += val;

    if (g->player.health > 100)
        g->player.health = 100;

    g->map.mapData[y][x] = FLOOR;
    sprintf(g->msg, "+%d HEALTH", val);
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
    int rooms_max    = rooms_height * rooms_width;
    int start_y      = g->map.start_y; // start room
    int start_x      = g->map.start_x;
    int end_y        = g->map.end_y; // end room
    int end_x        = g->map.end_x;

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
            if(!do_spawn_enemy)
                continue;

            // Random X
            int random_offset = -2 + rand() % 5;
            int enemy_x = ((rx*ROOM_WIDTH)  + ROOM_WIDTH / 2) + random_offset;

            // Random Y
            random_offset = -2 + rand() % 5;
            int enemy_y = ((ry*ROOM_HEIGHT) + ROOM_HEIGHT / 2) + random_offset;

            Enemy e = Enemy_Spawn(enemy_x, enemy_y);
            e.symbol = 'E'; // TODO: MORE ENEMY TYPES
            g->enemies[g->enemy_count] = e;
            g->enemy_count++;
        }
    }
}

void Game_State_Change(Game *g, int state)
{
    switch (state)
    {
    case GS_MAIN_MENU:
        system("cls");
        g->state = GS_MAIN_MENU;
        break;
    case GS_MAP:
        system("cls");
        g->state = GS_MAP;
        break;
    case GS_COMBAT:
        system("cls");
        sprintf(g->msg, "Combat Started. . .");
        g->state = GS_COMBAT;
        break;
    case GS_WIN:
        system("cls");
        g->state = GS_WIN;
        break;
    case GS_LOSE:
        system("cls");
        g->state = GS_LOSE;
        break;
    }
}

Game Game_Init()
{
    Game g;

    Game_State_Change(&g, GS_MAIN_MENU);
    g.floor = 1;
    sprintf(g.msg, "");

    Map_Generate(&g.map);
    Game_Spawn_Items(&g);

    g.player = Player_Init();
    Player_Place(&g.player, 1, 1);

    g.map.visited[g.player.y / ROOM_HEIGHT][g.player.x / ROOM_WIDTH] = 1;

    Game_Wipe_Enemies(&g);

    Screen_Render(&g);
    return g;
}
#include <stdio.h>
#include <stdlib.h> // exit
#include <conio.h>  // polling
#include <time.h>

#include "gamestate.h"
#include "messagelog.h"
#include "game.h"
#include "input.h"
#include "player.h"
#include "enemy.h"
#include "screen.h"
#include "map.h"
#include "collision.h"
#include "colors.h"

void Mark_Visited(Game *g)
{
    if (g->map.visited[g->player.y / ROOM_HEIGHT][g->player.x / ROOM_WIDTH] == 0)
    {
        if(g->player.y != 1 && g->player.x != 1)
            Msg_Add(&g->msglog, "You venture deeper into the dugeon. . .");
        g->map.visited[g->player.y / ROOM_HEIGHT][g->player.x / ROOM_WIDTH] = 1;
        g->stats.rooms_entered++;
    }
}

void Gamestate_Map(Game *g, char input)
{  
    switch(input)
    {
        case 'w': // UP
        case 'W':
            Player_Move(&g->player, 0, -1);
            break;
        case 's': // DOWN
        case 'S':
            Player_Move(&g->player, 0, 1);
            break;
        case 'a': // LEFT
        case 'A':
            Player_Move(&g->player, -1, 0);
            break;
        case 'd': // RIGHT
        case 'D':
            Player_Move(&g->player, 1, 0);
            break;
        case 'r': // REFRESH
        case 'R':
            system("cls");
            Msg_Add(&g->msglog, "Screen cleared, hopefully it looks better.");
            break;
        case KEY_ESC: // QUIT TO MAIN MENU
            Gamestate_Change(g, GS_MAIN_MENU);
            break;
        case 'p':
        case 'P':
            Game_Increase_Floor(g);
            break;
        default:
            if (input != 0)
                Msg_Add(&g->msglog, "Command not recognized.");
            break;
    }

    if (Col_Check_Player(g))
        g->stats.steps++;
    Game_Update_Enemies(g);
    Col_Check_Enemies(g);
    Col_Check_Combat(g);
    Mark_Visited(g);
    
}

void Gamestate_Main_Menu(Game *g, char input)
{
    switch (input)
    {
        case ' ':
            Gamestate_Change(g, GS_MAP);
            break;

        case KEY_ESC:
            exit(0);
            break;

        default:
            break;
    }
}

void Gamestate_Display_Next_Turn(Game *g, int type)
// helper for State_Combat
{
    switch(type)
    {
        case ATK:
            sprintf(g->msg_next_turn, "Enemy will "C_HRED"ATK"C_RESET" for "C_HRED"[%d]"C_RESET"\n", g->current_enemy->strength);
            break;

        case DEF:
            sprintf(g->msg_next_turn, "Enemy will "C_HBLUE"DEF"C_RESET" for "C_HBLUE"[%d]"C_RESET"\n", g->current_enemy->strength);
            break;

        case SCALE:
            sprintf(g->msg_next_turn, "Enemy will "C_HGREEN"BUFF"C_RESET" for "C_HGREEN"[%d]"C_RESET"\n", g->current_enemy->scale);
            break;

        default:
            sprintf(g->msg_next_turn, "Shut down your computer and lock the door. . .\n");
    }
}

void Gamestate_Display_Current_Turn(Game *g, int type)
{

    switch(type)
    {
        case ATK:
            sprintf(g->msg_current_turn, "Enemy "C_RED"ATTACKED"C_RESET" for [%d]\n", g->current_enemy->strength);
            break;

        case DEF:
            sprintf(g->msg_current_turn, "Enemy "C_BLUE"DEFENDED"C_RESET" for [%d]\n", g->current_enemy->strength);
            break;

        case SCALE:
            sprintf(g->msg_current_turn, "Enemy "C_GREEN"BUFFED"C_RESET" for [%d]\n", g->current_enemy->scale);
            break;

        case 99: // init
            if(g->current_enemy->name == NULL)
                sprintf(g->msg_current_turn, "name error\n");
            sprintf(g->msg_current_turn, "An enemy %s approaches. . .\n", g->current_enemy->name);
            break;

        default:
            sprintf(g->msg_current_turn, "Shut down your computer and lock the door. . .\n");
    }
}

void Gamestate_Enter_Combat(Game *g)
{
    Gamestate_Display_Current_Turn(g, 99);
    Gamestate_Display_Next_Turn(g, g->current_enemy->turn_pattern[g->current_enemy->current_turn+1]);
}

void Gamestate_Combat(Game *g, char input)
{
    char msgbuffer[MSG_SIZE];

    system("cls");

    //printf("DEBUG: TURN %d\n", g->current_enemy->current_turn);
    //printf("DEBUG: ENEMY DOING: %d\n", g->current_enemy->turn_pattern[g->current_enemy->current_turn]);

    bool valid_turn = true;
    int next_turn = (g->current_enemy->current_turn + 1) % PATTERN_SIZE;
    int cur_turn = g->current_enemy->current_turn;

    // Player's turn
    switch(input)
    {
        case '1': // attack
        {
            snprintf(msgbuffer, MSG_SIZE, C_RED"ATK"C_RESET" %s FOR "C_RED"[%d]"C_RESET" DMG", g->current_enemy->name, g->player.strength);
            Msg_Add(&g->msglog, msgbuffer);
            Game_Player_Attack(g);
            break;
        }
        case '2':
        {
            snprintf(msgbuffer, MSG_SIZE,C_BLUE"DEFENDED"C_RESET" for "C_BLUE"[%d]"C_RESET, g->player.strength);
            Msg_Add(&g->msglog, msgbuffer);
            g->player.defense += g->player.strength;
            break;
        }
        case '3':
        {
            Msg_Add(&g->msglog, "Attack 3!");
            break;
        }
        case '4':
        {
            Msg_Add(&g->msglog, "Attack 4!");
            break;
        }
        default:
        {
        if (input != 0)
            Msg_Add(&g->msglog, "Command not recognized");
            valid_turn = false;
        break;
        }
    }

    if (!valid_turn)
        return;

    // Say what enemy is going to do next turn
    if (g->current_enemy->current_turn < PATTERN_SIZE-1)
        Gamestate_Display_Next_Turn(g, g->current_enemy->turn_pattern[next_turn]);
    else
        Gamestate_Display_Next_Turn(g, g->current_enemy->turn_pattern[0]);

    Gamestate_Display_Current_Turn(g, g->current_enemy->turn_pattern[cur_turn]);
    
    // Check for enemy death
    if (g->current_enemy->health <= 0)
    {
        Msg_Add(&g->msglog, "Enemy Slain!");
        Enemy_Death(g->current_enemy);
        Gamestate_Change(g, GS_MAP);
        g->player.defense = 0;
        if (Player_Gain_Xp(&g->player, 5))
        {
            snprintf(msgbuffer, MSG_SIZE, C_PURPLE"Level up! [%d]"C_RESET, g->player.level);
            Msg_Add(&g->msglog, msgbuffer);
            g->stats.hp_healed += 25;
        }

        g->stats.enemies_slain++;
        return;
    }

    // reset enemy block
    g->current_enemy->defense = 0;

    // Enemies turn
    switch(g->current_enemy->turn_pattern[g->current_enemy->current_turn])
    {
        case ATK:
            Game_Enemy_Attack(g);
            break;

        case DEF:
            g->current_enemy->defense += g->current_enemy->strength;
            break;

        case SCALE:
            g->current_enemy->strength += g->current_enemy->scale;
            break;
    }

    // turn pattern 
    if (g->current_enemy->current_turn < PATTERN_SIZE-1)
        g->current_enemy->current_turn++;
    else
        g->current_enemy->current_turn = 0;

    // increase turn number (how many so far)
    g->current_enemy->num_turn++;

    // Check for enemy death
    if (g->player.health <= 0)
    {
        Gamestate_Change(g, GS_LOSE);
    }

    g->stats.turns_taken++;
}


void Gamestate_Win(Game *g)
{
    return;
}

void Gamestate_Lose(Game *g, int input)
{
    switch(input)
    {
        case ' ':
            Game_Init(g);
            Gamestate_Change(g, GS_MAIN_MENU);
            break;
        case KEY_ESC:
            exit(0);
            break;
    }

    return;
}

void Gamestate_Change(Game *g, int state)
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
            Gamestate_Enter_Combat(g);
            Msg_Add(&g->msglog, "Combat Started. . .");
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
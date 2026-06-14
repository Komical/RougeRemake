#include <stdio.h>
#include <stdlib.h> // exit
#include <conio.h>  // polling
#include <time.h>
#include <math.h> // sqrt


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
            //break;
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
    // add if getting impatient into display next turn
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
//adds a msg about what the enemy just did
{
    if(g->current_enemy->name == NULL)
    {
        Msg_Add(&g->msglog, "ERROR: NULL ENEMY NAME\n");
        return;
    }

    char msgbuffer[MSG_SIZE];
    switch(type)
    {
        case ATK:
            snprintf(msgbuffer, MSG_SIZE, C_GREEN"[%d] "C_RED"%s "C_RED"ATTACKED"C_RESET" for [%d]", g->current_enemy->num_turn, g->current_enemy->name, g->current_enemy->strength);
            Msg_Add(&g->msglog, msgbuffer);
            break;

        case DEF:
            snprintf(msgbuffer, MSG_SIZE, C_GREEN"[%d] "C_RED"%s "C_BLUE"DEFENDED"C_RESET" for [%d]", g->current_enemy->num_turn, g->current_enemy->name,g->current_enemy->strength);
            Msg_Add(&g->msglog, msgbuffer);
            break;

        case SCALE:
            snprintf(msgbuffer, MSG_SIZE, C_GREEN"[%d] "C_RED"%s "C_GREEN"BUFFED"C_RESET" to [%d]", g->current_enemy->num_turn, g->current_enemy->name,g->current_enemy->strength);
            Msg_Add(&g->msglog, msgbuffer);
            break;

        case 99: // init
            snprintf(msgbuffer, MSG_SIZE, C_RED"A %s approaches. . ."C_RESET, g->current_enemy->name);
            Msg_Add(&g->msglog, msgbuffer);
            break;

        default:
            Msg_Add(&g->msglog, "Shut down your computer and lock the door. . .\n");
    }
}

void Gamestate_Enter_Combat(Game *g)
{
    Gamestate_Display_Current_Turn(g, 99);
    Gamestate_Display_Next_Turn(g, g->current_enemy->turn_pattern[g->current_enemy->current_turn]);
}

void Gamestate_Combat(Game *g, char input)
{
    char msgbuffer[MSG_SIZE];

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
            Game_Player_Attack(g, g->player.strength);
            break;
        }
        case '2': // block
        {
            snprintf(msgbuffer, MSG_SIZE,C_BLUE"DEFENDED"C_RESET" for "C_BLUE"[%d]"C_RESET, g->player.strength);
            Msg_Add(&g->msglog, msgbuffer);
            g->player.defense += g->player.strength;
            break;
        }
        case '3': // scale
        {
            snprintf(msgbuffer, MSG_SIZE,C_RED"SELF DMG"C_RESET" for "C_RED"[%d], "C_GREEN"SCALE"C_RESET"for "C_GREEN"[%d]"C_RESET, (g->player.strength/3) + g->floor*5, g->floor*2);
            Msg_Add(&g->msglog, msgbuffer);
            g->player.health -= (g->player.strength/3) + g->floor*5;
            g->player.strength += g->floor*2;
            break;
        }
        case '4': // heal
        {
            snprintf(msgbuffer, MSG_SIZE,C_GREEN"HEALED"C_RESET" for "C_GREEN"[%d]"C_RESET, g->player.strength/5);
            Msg_Add(&g->msglog, msgbuffer);
            Player_Gain_Health(&g->player, g->player.strength/5);
            g->stats.hp_healed += (int)(sqrt(g->player.strength) * 2);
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

    // 2 enemy block 
    g->current_enemy->defense = g->current_enemy->defense/2;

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

    // double str if % 24 num_turn
    if (( g->current_enemy->num_turn % 16) == 0 && g->current_enemy->num_turn != 0)
    {
        snprintf(msgbuffer, MSG_SIZE, "Be careful..."C_RED" %s is getting impatient. "C_BLUE"[*2 STR]"C_RESET, g->current_enemy->name);
        Msg_Add(&g->msglog, msgbuffer);
        Enemy_Impatient(g->current_enemy);
    }

    // Say what enemy is going to do next turn
    Gamestate_Display_Next_Turn(g, g->current_enemy->turn_pattern[next_turn]);
    Gamestate_Display_Current_Turn(g, g->current_enemy->turn_pattern[cur_turn]);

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

    // half player's block
    g->player.defense = g->player.defense/2;
}


void Gamestate_Win(Game *g, int input)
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
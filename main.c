// Standard Libs
#include <stdio.h>
#include <stdlib.h> // exit
#include <conio.h>  // polling
#include <time.h>

// MY LIBS
#include "input.h"
#include "player.h"
#include "screen.h"
#include "map.h"
#include "game.h"
#include "collision.h"
#include "colors.h"

//Keys
#define KEY_ESC 27


void Mark_Visited(Game *g)
{
    if (g->map.visited[g->player.y / ROOM_HEIGHT][g->player.x / ROOM_WIDTH] == 0)
    {
        if(g->player.y != 1 && g->player.x != 1)
            sprintf(g->msg,"You venture deeper into the dugeon. . .");
        g->map.visited[g->player.y / ROOM_HEIGHT][g->player.x / ROOM_WIDTH] = 1;
    }
}

void State_Map(Game *g, char input)
{  
    switch(input)
    {
        case 'w': // UP
            Player_Move(&g->player, 0, -1);
            break;
        case 's': // DOWN
            Player_Move(&g->player, 0, 1);
            break;
        case 'a': // LEFT
            Player_Move(&g->player, -1, 0);
            break;
        case 'd': // RIGHT
            Player_Move(&g->player, 1, 0);
            break;
        case 'r': // REFRESH
            system("cls");
            sprintf(g->msg,"Screen cleared, hopefully it looks better.");
            break;
        case KEY_ESC: // QUIT TO MAIN MENU
            Game_State_Change(g, GS_MAIN_MENU);
            break;
        case 'p':
            Game_Increase_Floor(g);
            break;
        default:
            if (input != 0)
                sprintf(g->msg,"Command not recognized.");
            break;
    }

    Col_Check_Player(g);
    Game_Update_Enemies(g);
    Col_Check_Enemies(g);
    Col_Check_Combat(g);
    
    Mark_Visited(g);
}

void State_Main_Menu(Game *g, char input)
{
    switch (input)
    {
        case ' ':
            Game_State_Change(g, GS_MAP);
            break;

        case KEY_ESC:
            exit(0);
            break;

        default:
            break;
    }
}

void State_Combat(Game *g, char input)
{
    system("cls");
    switch(input)
    {
        case '1': // 1
        {
            sprintf(g->msg, "Enemy Slain!");
            Enemy_Death(g->current_enemy);
            Game_State_Change(g, GS_MAP);
            break;
        }
        case '2':
        {
            sprintf(g->msg, "Attack 2!");
            break;
        }
        case '3':
        {
            sprintf(g->msg, "Attack 3!");
            break;
        }
        case '4':
        {
            sprintf(g->msg, "Attack 4!");
            break;
        }
        default:
        {
        if (input != 0)
            sprintf(g->msg,"Command not recognized.");
        break;
        }
    }
}

void State_Win(Game *g)
{
    return;
}

int main(void)
{
    srand(time(NULL));
    Game g = Game_Init();
    // Game Loop
    while (1)
    {
        char input = Input_Handle();

        if (input == 0)
        {
            continue;
        }

        switch(g.state)
        {
            case GS_MAIN_MENU:
                State_Main_Menu(&g, input);
                break;

            case GS_MAP:
                State_Map(&g, input);
                break;

            case GS_COMBAT:
                State_Combat(&g, input);
                break;

            case GS_WIN:
                State_Win(&g);
                break;
        }
        Screen_Render(&g);
    }
}
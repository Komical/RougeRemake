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
            g->redraw = true;
            g->state = GS_MAIN_MENU;
            break;
        case 'p':
            Game_Increase_Floor(g);
            break;
        default:
            if (input != 0)
                sprintf(g->msg,"Command not recognized.");
            break;
    }

    Col_Check_Combat(g);
    Col_Check_Player(g);
    Mark_Visited(g);
}

void State_Main_Menu(Game *g, char input)
{
    switch (input)
    {
        case ' ':
            g->state = GS_MAP;
            g->redraw = true;
            break;

        case KEY_ESC:
            exit(0);
            break;

        default:
            break;
    }
}

void State_Combat(Game *g)
{
    g->redraw = true;
    sprintf(g->msg, "Enemy Slain!");
    Enemy_Death(g->current_enemy);
    g->state = GS_MAP;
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

        if (input != 0)
            g.redraw = true;

        switch(g.state)
        {
            case GS_MAIN_MENU:
                State_Main_Menu(&g, input);
                break;

            case GS_MAP:
                State_Map(&g, input);
                break;

            case GS_COMBAT:
                State_Combat(&g);
                break;

            case GS_WIN:
                State_Win(&g);
                break;
        }

        if (g.redraw)
        {
            Screen_Render(&g);
            g.redraw = false;
        }
    }
}
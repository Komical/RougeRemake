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


void Mark_Visited(Player *p, Map *m)
{
    if (m->visited[p->y / ROOM_HEIGHT][p->x / ROOM_WIDTH] == 0)
    {
        Screen_Set_Msg("You Venture one room deeper into the dungeon. . .");
        m->visited[p->y / ROOM_HEIGHT][p->x / ROOM_WIDTH] = 1;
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
            Screen_Set_Msg("Screen Refreshed, Hopefully it looks better.");
            break;
        case KEY_ESC: // QUIT TO MAIN MENU
            g->redraw = true;
            g->state = GS_MAIN_MENU;
            break;
        default:
            if (input != 0)
                Screen_Set_Msg("Command not recognized");
            break;
    }

    Col_Check_Player(g);
    Mark_Visited(&g->player, &g->map);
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
    return;
}

void Game_Init(Game *g)
{
    srand(time(NULL));

    g->state = GS_MAIN_MENU;
    g->floor = 1;

    Map_Generate(&g->map);

    Player_Init(&g->player);
    Player_Place(&g->player, 1, 1);

    g->map.visited[g->player.y / ROOM_HEIGHT][g->player.x / ROOM_WIDTH] = 1;

    g->redraw = true;
}

int main(void)
{
    Game g;

    Game_Init(&g);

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
        }

        if (g.redraw)
        {
            Screen_Render(&g);
            g.redraw = false;
        }
    }
}
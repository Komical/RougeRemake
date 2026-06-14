// Standard Libs
#include <stdio.h>
#include <stdlib.h>  // exit
#include <conio.h>   // input polling
#include <time.h>    // for random
#include <windows.h> // screen size

// MY LIBS
#include "game.h"
#include "gamestate.h"
#include "input.h"
#include "player.h"
#include "enemy.h"
#include "screen.h"
#include "map.h"
#include "collision.h"
#include "colors.h"

void GetTerminalSize(int *width, int *height)
{
    CONSOLE_SCREEN_BUFFER_INFO csbi;

    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);

    *width  = csbi.srWindow.Right  - csbi.srWindow.Left + 1;
    *height = csbi.srWindow.Bottom - csbi.srWindow.Top  + 1;
}

bool Screen_Size_Warning(int *width, int *height)
{
    if (*width < 128 || *height < 48)
    {
        system("cls");
        printf(C_RED"Screen is too small, please make window bigger\n"C_RESET);
        printf("Fullscreen is reccomended\n");
        printf("Width: %d\n", *width);
        printf("Height: %d\n", *height);
        printf("Width needed: 128\n");
        printf("Height needed: 48\n");
        printf("Press any key to try again.\n");
        return 1;
    }
    return 0;
}

int main(void)
{
    srand(time(NULL));
    Game g;
    Game_Init(&g);
    int w, h; // width, and height of screen

    GetTerminalSize(&w, &h);
    Screen_Size_Warning(&w, &h);

    //g.player.strength = 30;
    //Player_Level_Up(&g.player);

    // Game Loop
    while (1)
    {
        char input = Input_Handle();

        if (input == 0)
        {
            continue;
        }

        GetTerminalSize(&w, &h);
        if (Screen_Size_Warning(&w, &h))
        {
            continue;
        }

        switch(g.state)
        {
            case GS_MAIN_MENU:
                Gamestate_Main_Menu(&g, input);
                break;

            case GS_MAP:
                Gamestate_Map(&g, input);
                break;

            case GS_COMBAT:
                Gamestate_Combat(&g, input);
                break;

            case GS_WIN:
                Gamestate_Win(&g, input);
                break;
            
            case GS_LOSE:
                Gamestate_Lose(&g, input);
                break;
        }
        

        Screen_Render(&g);
        //printf("Width: %d\n", w);
        //printf("Height: %d\n", h);
    }
}
// Standard Libs
#include <stdio.h>
#include <stdlib.h> // exit
#include <conio.h>  // polling
#include <time.h>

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

int main(void)
{
    srand(time(NULL));
    Game g;
    Game_Init(&g);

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
                Gamestate_Main_Menu(&g, input);
                break;

            case GS_MAP:
                Gamestate_Map(&g, input);
                break;

            case GS_COMBAT:
                Gamestate_Combat(&g, input);
                break;

            case GS_WIN:
                Gamestate_Win(&g);
                break;
            
            case GS_LOSE:
                Gamestate_Lose(&g, input);
                break;
        }
        
        Screen_Render(&g);
    }
}
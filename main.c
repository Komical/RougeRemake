#include <stdio.h>
#include <stdlib.h> // exit
#include <conio.h>  // polling

// MY LIBS
#include "input.h"
#include "player.h"
#include "screen.h"


void main()
{
    system("cls");

    Player p;
    Player_Init(&p, 1, 1);
    Screen_Render(&p);

    // Game Loop
    while (1)
    {
        char input = Input_Handle();

        switch(input)
        {
            case 'w': // UP
                Player_Move(&p, 0, -1);
                break;
            case 's': // DOWN
                Player_Move(&p, 0, 1);
                break;
            case 'a': // LEFT
                Player_Move(&p, -1, 0);
                break;
            case 'd': // RIGHT
                Player_Move(&p, 1, 0);
                break;
            case 'q': // QUIT
                printf("User requested exit.");
                exit(0);
            case 'r': // REFRESH
                system("cls");
                break;
            default:
                // printf("input: %c not recognized\n", input);
        }

        if (input != 0)
            Screen_Render(&p);
    }
}
#include <stdio.h>
#include <conio.h>
#include <stdlib.h>

#include "screen.h"
#include "player.h"

#define HEIGHT  24
#define WIDTH   80

// Color 
#define HYEL        "\e[0;93m"
#define COLOR_RESET "\e[0m"

// Util
#define CURSOR_ENABLE  "\e[?25h"
#define CURSOR_DISABLE "\e[?25l"
#define CURSOR_HOME    "\033[H"

void Screen_Render(Player *p)
{
    int col, line;
    int x, y;
    char map[HEIGHT][WIDTH];

    printf(CURSOR_DISABLE);
    printf(CURSOR_HOME);

    // MSG 
    printf("MSG: TESTING MESSAGE, TESTING MESSAGE, TESTING MESSAGE, TESTING MESSAGE\n");
    printf("\n");

    // GAME SCREEN
    for(x = 0; x < WIDTH+2; x++) printf("-"); printf("\n"); // TOP BORDER
    for (y = 0; y < HEIGHT; y++)
    {
        printf("|"); // L BORDER
        for(x = 0; x < WIDTH; x++)
        {
            // PLAYER
            if(x == p->x && y == p->y)
                printf(HYEL"@"COLOR_RESET);
                //printf("@");
            else
                printf(".");
        }
        printf("|"); // R BORDER
        printf("\n");
    }
    for(x = 0; x < WIDTH+2; x++) printf("-"); printf("\n"); // BOTTOM BORDER

    // UI
    printf("\n");
    printf("       HEALTH: [100]    STRENGTH: [1]    COIN: [-100]    EXP: [100]\n");
}
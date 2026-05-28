#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include <string.h>

#include "screen.h"
#include "player.h"
#include "map.h"

// var
static char currentMsg[100] = "";

void Screen_Render(Player *p, Map *m)
{
    int col, line;
    int x, y;

    char msg[100];

    printf(CURSOR_DISABLE);
    printf(CURSOR_HOME);

    // MSG 
    printf("MSG: %s", currentMsg);
    printf(CURSOR_CLEAR_LINE);
    printf("\n\n");

    
    // GAME SCREEN
    for(x = 0; x < m->width+4; x++) printf(BG_WHITE"-"C_RESET); printf("\n"); // TOP BORDER
    for (y = 0; y < m->height; y++)
    {
        printf(BG_WHITE"|"C_RESET); // L BORDER
        printf(BG_WHITE"|"C_RESET); // L BORDER
        for(x = 0; x < m->width; x++)
        {
            // PLAYER
            if(x == p->x && y == p->y)
                printf(C_BYELLOW"@"C_RESET);
                //printf("@");
            else
                printf("%c", m->mapData[y][x]);
        }
        printf(BG_WHITE"|"C_RESET); // R BORDER
        printf(BG_WHITE"|"C_RESET); // R BORDER
        printf("\n");
    }
    for(x = 0; x < m->width+4; x++) printf(BG_WHITE"-"C_RESET); printf("\n"); // BOTTOM BORDER

    // UI
    printf("\n");
    printf("             HEALTH: [100]    STRENGTH: [1]    COIN: [-100]    EXP: [100]\n");
}

void Screen_Set_Msg(char *msg)
{
    strncpy(currentMsg, msg, sizeof(currentMsg)-1);
    currentMsg[sizeof(currentMsg) - 1]= '\0';
}
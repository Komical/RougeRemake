#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include <string.h>

#include "screen.h"
#include "player.h"
#include "map.h"
#include "game.h"

// var
static char currentMsg[100] = "";

void Screen_Render_Map(Game *g)
{

    if(g->redraw == false)
    {
        return;
    }

    int col, line;
    int x, y;

    char msg[100];

    printf(CURSOR_DISABLE);

    // resets cursor, disable for debug mode.
    printf(CURSOR_HOME);

    // MSG 
    printf("MSG: %s", currentMsg);
    printf(CURSOR_CLEAR_LINE);
    printf("\n\n");

    
    // GAME SCREEN
    for(x = 0; x < g->map.width+4; x++) printf(BG_WHITE"-"C_RESET); printf("\n"); // TOP BORDER
    for (y = 0; y < g->map.height; y++)
    {
        printf(BG_WHITE"||"C_RESET); // L BORDER
        for(x = 0; x < g->map.width; x++)
        {
            
            if(x == g->player.x && y == g->player.y)
            // PLAYER
            {
                printf(C_BYELLOW"@"C_RESET);
                continue;
            }

            int rx = x / ROOM_WIDTH;
            int ry =  y / ROOM_HEIGHT;

            if (!g->map.visited[ry][rx])
            {
                printf(" ");
                continue;
            }

            switch (g->map.mapData[y][x])
            {
                case WALL:
                {
                    printf(BG_BBLACK"%c"C_RESET, g->map.mapData[y][x]);
                    break;
                }
                case FLOOR:
                {
                    printf("%c", g->map.mapData[y][x]);
                    break;
                }
                case DOOR:
                {
                   printf(C_YELLOW"%c"C_RESET, g->map.mapData[y][x]);
                   break; 
                }
                default:
                {
                    printf("%c", g->map.mapData[y][x]);
                    break;
                }
            }
        }
        printf(BG_WHITE"||"C_RESET); // R BORDER
        printf("\n");
    }
    for(x = 0; x < g->map.width+4; x++) printf(BG_WHITE"-"C_RESET); printf("\n"); // BOTTOM BORDER

    // UI
    printf("\n");
    printf("             HEALTH: [100]    STRENGTH: [1]    COIN: [-100]    EXP: [100]\n");
}

void Screen_Set_Msg(char *msg)
{
    strncpy(currentMsg, msg, sizeof(currentMsg)-1);
    currentMsg[sizeof(currentMsg) - 1]= '\0';
}
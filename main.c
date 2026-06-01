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
#include "collision.h"
#include "colors.h"


void Mark_Visited(Player *p, Map *m)
{
    if (m->visited[p->y / ROOM_HEIGHT][p->x / ROOM_WIDTH] == 0)
    {
        Screen_Set_Msg("You Venture one room deeper into the dungeon. . .");
        m->visited[p->y / ROOM_HEIGHT][p->x / ROOM_WIDTH] = 1;
    }
}

int main(void)
{
    system("cls");

    srand(time(NULL));

    // Init map
    Map m;
    Map_Generate(&m);

    // Init Player
    Player p;
    Player_Init(&p, 1, 1);

    //show current room
    m.visited[p.y / ROOM_HEIGHT][p.x / ROOM_WIDTH] = 1;

    // initial render
    Screen_Render(&p, &m);


    // Game Loop
    while (1)
    {
        char input = Input_Handle();

        if (input != 0)
        {    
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
                    Screen_Set_Msg("User Requested Exit, Goodbye!");
                    Screen_Render(&p, &m);
                    printf(CURSOR_ENABLE);
                    return 0;
                case 'r': // REFRESH
                    system("cls");
                    Screen_Set_Msg("Screen Refreshed, Hopefully it looks better.");
                    break;
                default:
                    Screen_Set_Msg("Command not recognized");
                    break;
            }

            Col_Check_Player(&p, &m);
            Mark_Visited(&p, &m);
            Screen_Render(&p, &m);
        }
    }
}
#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include <string.h>

#include "screen.h"
#include "player.h"
#include "map.h"
#include "game.h"
#include "messagelog.h"
#include "enemy.h"

//ART - MAKE THIS WORK LATER
const char sprite_spider[] = {
    #embed "art_spider.txt"
    ,0};

const char sprite_skull[] = {
#embed "art_skull.txt"
,0};

const char sprite_wizard[] = {
#embed "art_wizard.txt"
,0};

void Screen_Render_Map(Game *g)
{
    int col, line;
    int x, y;

    printf(CURSOR_DISABLE);

    // resets cursor, disable for debug mode.
    printf(CURSOR_HOME);

    // MSG 
    for (int i = 0; i < MSG_COUNT; i++)
    {
        printf(CURSOR_CLEAR_LINE);
        const char *msg = Msg_Get(&g->msglog, i);
        printf("[%d]: %s\n", i+1, msg);
    }

    printf("\n");
    
    // GAME SCREEN
    for(x = 0; x < g->map.width+4; x++) printf(BG_WHITE"-"C_RESET); printf("\n"); // TOP BORDER
    for (y = 0; y < g->map.height; y++)
    {
        printf(" "BG_WHITE"|"C_RESET); // L BORDER
        for(x = 0; x < g->map.width; x++)
        {
            // Print Player
            if(x == g->player.x && y == g->player.y)
            // PLAYER
            {
                printf(C_BYELLOW"@"C_RESET);
                continue;
            }

            // only print visited rooms
            // FOG OF WAR
            int rx = x / ROOM_WIDTH;
            int ry =  y / ROOM_HEIGHT;

            if (!g->map.visited[ry][rx])
            {
                printf(" ");
                continue;
            }

            // Print Enemies
            bool did_spawn_enemy = false;
            for (int i = 0; i < g->enemy_count; i++)
                if (g->enemies[i].x == x && g->enemies[i].y == y)
                {
                    printf(C_BRED"%c"C_RESET, g->enemies[i].symbol);
                    did_spawn_enemy = true;
                    break;
                }

            if (did_spawn_enemy)
                continue;

            // print map content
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
                case STAIR:
                case DOOR:
                {
                   printf(C_YELLOW"%c"C_RESET, g->map.mapData[y][x]);
                   break; 
                }
                case COIN:
                {
                   printf(C_BYELLOW"%c"C_RESET, g->map.mapData[y][x]);
                   break; 
                }
                case HEALTH:
                {
                    printf(C_GREEN"%c"C_RESET, g->map.mapData[y][x]);
                    break;
                }
                default:
                {
                    printf("%c", g->map.mapData[y][x]);
                    break;
                }
            }
        }
        printf(BG_WHITE"|"C_RESET" "); // R BORDER
        printf("\n");
    }
    for(x = 0; x < g->map.width+4; x++) printf(BG_WHITE"-"C_RESET); printf("\n"); // BOTTOM BORDER

    // UI
    printf("\n");
    printf(        "FLOOR: [%d]",        g->floor                 );
    printf(C_GREEN "    HEALTH: [%d/%d]",   g->player.health, g->player.max_health );    
    printf(C_BLUE  "    STRENGTH: [%d]", g->player.strength       );    
    printf(C_YELLOW"    GOLD: [%d]",     g->player.gold           );
    printf(C_PURPLE"    EXP: [%d/%d]"C_RESET"\n\n",  g->player.xp, g->player.max_xp);
}

void Screen_Render_Main_Menu(Game *g)
{
    system("cls");
    printf("MAIN MENU. SPACEBAR TO START");
    return;
}

void Screen_Render_Combat(Game *g)
{
    char msgbuffer[MSG_SIZE];
    int screen_width = 80;
    int screen_height = 20;
    Enemy *e = g->current_enemy;

    //Enemy portrait

    // MSG 
    for (int i = 0; i < MSG_COUNT; i++)
    {
        printf(CURSOR_CLEAR_LINE);
        const char *msg = Msg_Get(&g->msglog, i);
        printf("[%d]: %s\n", i+1, msg);
    }
    printf("\n");

    for(int i = 0; i < screen_width; i++)
        printf(BG_WHITE" "C_RESET);

    printf("\n");

    switch(e->type)
    {
        case ENEMY_WIZARD:
            printf(sprite_wizard);
            break;

        case ENEMY_SPIDER:
            printf(sprite_spider);
            break;
        
        case ENEMY_SKULL:
            printf(sprite_skull);
            break;
    }

    printf("\n");

    printf(g->msg_current_turn);
    printf(g->msg_next_turn);

    // print enemy stats: health, current turn, maybe have it in red or a diff color
    printf(C_RED     "ENEMY: "C_RESET                                        );
    printf(C_BLUE    "STRENGTH: [%d]  "C_RESET   , e->strength               );
    printf(C_CYAN    "DEF: [%d]  "C_RESET        , e->defense                );
    printf(C_GREEN   "HEALTH: [%d/%d]\n"C_RESET  , e->health, e->max_health  );

    for(int i = 0; i < screen_width; i++)
        printf(BG_WHITE" "C_RESET);

    printf("\n");

    // player msg set we need to print the turn number somewhere idk
    //snprintf(msgbuffer, MSG_SIZE, "PLAYER "C_GREEN"[%d]"C_RESET": %s", e->num_turn, g->msglog);
    //Msg_Add(&g->msglog, msgbuffer);

    // player UI
    printf("\n");
    printf(        "FLOOR: [%d]",        g->floor                 );
    printf(C_GREEN "    HEALTH: [%d/%d]",   g->player.health, g->player.max_health);
    printf(C_CYAN  "    DEFENSE: [%d]",  g->player.defense        );
    printf(C_BLUE  "    STRENGTH: [%d]", g->player.strength       );    
    printf(C_YELLOW"    GOLD: [%d]",     g->player.gold           );
    printf(C_PURPLE"    EXP: [%d/%d]"C_RESET"\n\n",  g->player.xp, g->player.max_xp);

    // print 4 moves
    printf("[1]"C_RED" ATK  [%d]\t\t"  C_RESET, g->player.strength);
    printf("[2]"C_CYAN" DEF  [%d]\n"    C_RESET, g->player.strength);
    printf("[3] MOVE [3]\t\t");
    printf("[4] MOVE [4]\n");
}

void Screen_Render_Win(Game *g)
{
    system("cls");
    printf("You Win!\n");
    printf("TODO: Make this screen better");
}

void Screen_Render(Game *g)
{
    switch (g->state)
    {
        case GS_MAIN_MENU:
            Screen_Render_Main_Menu(g);
            break;

        case GS_MAP:
            Screen_Render_Map(g);
            break;
        
        case GS_COMBAT:
            Screen_Render_Combat(g);
            break;

        case GS_WIN:
            Screen_Render_Win(g);
            break;
    }
}


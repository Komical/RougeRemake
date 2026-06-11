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

// MENU SPRITES

const char SPRITE_MAIN_MENU[] = {
    #embed "art_main_menu.txt"
    ,0};

const char SPRITE_MAIN_MENU_ALT[] = {
    #embed "art_main_menu_alt.txt"
    ,0};

//ENEMY SPRITES 1-3
const char SPRITE_SPIDER[] = {
    #embed "enemies/art_spider.txt"
    ,0};

const char SPRITE_SKULL[] = {
    #embed "enemies/art_skull.txt"
    ,0};

const char SPRITE_GOBLIN[] = {
    #embed "enemies/art_goblin.txt"
    ,0};

//ENEMY SPRITES 4-6
const char SPRITE_WOLF[] = {
    #embed "enemies/art_wolf.txt"
    ,0};
    
const char SPRITE_KNIGHT[] = {
    #embed "enemies/art_knight.txt"
    ,0};

const char SPRITE_TANKER[] = {
    #embed "enemies/art_tanker.txt"
    ,0};

//ENEMY SPRITES 6-10
const char SPRITE_ASSASSIN[] = {
    #embed "enemies/art_assassin.txt"
    ,0};

const char SPRITE_PALADIN[] = {
    #embed "enemies/art_paladin.txt"
    ,0};

const char SPRITE_WIZARD[] = {
    #embed "enemies/art_wizard.txt"
    ,0};

void Screen_Render_Map(Game *g)
{
    int col, line;
    int x, y;

    printf(CURSOR_DISABLE);

    // resets cursor, disable for debug mode.
    printf(CURSOR_HOME);

    // MSG 
    for (int i = 0; i < MSG_COUNT_MAP; i++)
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
                case MERCHANT:
                {
                    printf(C_BLUE"%c"C_RESET, g->map.mapData[y][x]);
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
    printf(C_PURPLE"    [%d]EXP: [%d/%d]"C_RESET"\n\n",  g->player.level,g->player.xp, g->player.max_xp);
}

void Screen_Render_Main_Menu(Game *g)
{
    int r = rand() % 2;

    system("cls");

    printf(C_CYAN);
    if (r)
        printf(SPRITE_MAIN_MENU);
    else
        printf(SPRITE_MAIN_MENU_ALT);
    printf(C_RESET);

    printf("\n");
    
    // didnt feel like making a centering function. . .
    printf(C_HYELLOW"                                                     [SPACE] START\n"C_RESET);
    printf(C_HYELLOW"                                                     [ ESC ] QUIT\n" C_RESET);
    printf("\n");
    printf(C_CYAN   "                                                 HandCraftGames [2026]\n" C_RESET);
    return;
}

void Screen_Render_Combat(Game *g)
{
    system("cls");
    char msgbuffer[MSG_SIZE];
    int screen_width = 80;
    int screen_height = 20;
    Enemy *e = g->current_enemy;

    //Enemy portrait

    // MSG 
    for (int i = 0; i < MSG_COUNT_COMBAT; i++)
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
        case ENEMY_SPIDER:
            printf(SPRITE_SPIDER);
            break;
        
        case ENEMY_SKULL:
            printf(SPRITE_SKULL);
            break;

        case ENEMY_GOBLIN:
            printf(SPRITE_GOBLIN);
            break;


        case ENEMY_WOLF:
            printf(SPRITE_WOLF);
            break;

        case ENEMY_KNIGHT:
            printf(SPRITE_KNIGHT);
            break;

        case ENEMY_TANKER:
            printf(SPRITE_TANKER);
            break;
            

        case ENEMY_ASSASSIN:
            printf(SPRITE_ASSASSIN);
            break;
            
        case ENEMY_PALADIN:
            printf(SPRITE_PALADIN);
            break;        

        case ENEMY_WIZARD:
            printf(SPRITE_WIZARD);
            break;
    }

    printf("\n");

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
    printf(C_PURPLE"    [%d]EXP: [%d/%d]"C_RESET"\n\n",  g->player.level,g->player.xp, g->player.max_xp);

    // print 4 moves
    printf("[1]"C_RED" ATK [%d]\t\t\t"  C_RESET, g->player.strength);
    printf("[2]"C_CYAN" DEF [%d]\n"    C_RESET, g->player.strength);
    printf("[3]"C_RED" SELF DMG [%d]"C_GREEN" SCALE[%d]\t"C_RESET, (g->player.strength/3) + g->floor*5, g->floor*2);
    printf("[4]"C_GREEN" HEAL [%d]\n"C_RESET, g->player.strength/5);
}

void Screen_Render_Win(Game *g)
{
    system("cls");

        printf(" "        "______________________________________________________________________________________________________________________ \n");
    printf("#"        "                                                                                                                      "C_RESET"#\n");
    printf("#"C_GREEN "                                          Y O U   A R E  V I C T O R I O U S                                          "C_RESET"#\n");
    printf("#"        "                                                                                                                      "C_RESET"#\n");
    printf("#"        "                                                                                                                      "C_RESET"#\n");
    printf("#"C_CYAN  "                              The dungeon is vanquished. . .                                                          "C_RESET"#\n");
    printf("#"        "                                                                                                                      "C_RESET"#\n");
    printf("#"C_RED   "                              Enemies Slain: %03d                                                                      "C_RESET"#\n", g->stats.enemies_slain);
    printf("#"C_RED   "                              DMG done:      %05d                                                                    "C_RESET"#\n", g->stats.dmg_done);
    printf("#"C_RED   "                              DMG taken:     %05d                                                                    "C_RESET"#\n", g->stats.dmg_taken);
    printf("#"C_YELLOW"                              Gold Spent:    %03d/%03d                                                                  "C_RESET"#\n", g->stats.gold_spent, g->stats.gold_gathered);
    printf("#"C_GREEN "                              HP healed      %05d                                                                    "C_RESET"#\n", g->stats.hp_healed);
    printf("#"        "                              Floor:         %02d/10                                                                    "C_RESET"#\n", g->floor-1);
    printf("#"        "                              Turns taken:   %05d                                                                    "C_RESET"#\n", g->stats.turns_taken);
    printf("#"        "                              Steps:         %05d                                                                    "C_RESET"#\n", g->stats.steps);
    printf("#"        "                              Rooms entered: %03d                                                                      "C_RESET"#\n", g->stats.rooms_entered);
    printf("#"        "                                                                                                                      "C_RESET"#\n");
    printf("#"C_CYAN  "                              [SPACE] Conquer another                                                                 "C_RESET"#\n");
    printf("#"C_CYAN  "                              [ ESC ] End on a good note. . .                                                         "C_RESET"#\n");
    printf("#"        "                                                                                                                      "C_RESET"#\n");
    printf("#"        "                                                                                                                      "C_RESET"#\n");
    printf("#"        "                                                                                                                      "C_RESET"#\n");
    printf("#"        "______________________________________________________________________________________________________________________"C_RESET"#\n");
}

void Screen_Render_Lose(Game *g)
{
    system("cls");

    printf(" "        "______________________________________________________________________________________________________________________ \n");
    printf("#"        "                                                                                                                      "C_RESET"#\n");
    printf("#"C_RED   "                                               Y O U   H A V E   F A L L E N                                          "C_RESET"#\n");
    printf("#"        "                                                                                                                      "C_RESET"#\n");
    printf("#"        "                                                                                                                      "C_RESET"#\n");
    printf("#"C_CYAN  "                              The road ends here traveller. . .                                                       "C_RESET"#\n");
    printf("#"        "                                                                                                                      "C_RESET"#\n");
    printf("#"C_RED   "                              Enemies Slain: %03d                                                                      "C_RESET"#\n", g->stats.enemies_slain);
    printf("#"C_RED   "                              DMG done:      %05d                                                                    "C_RESET"#\n", g->stats.dmg_done);
    printf("#"C_RED   "                              DMG taken:     %05d                                                                    "C_RESET"#\n", g->stats.dmg_taken);
    printf("#"C_YELLOW"                              Gold Spent:    %03d/%03d                                                                  "C_RESET"#\n", g->stats.gold_spent, g->stats.gold_gathered);
    printf("#"C_GREEN "                              HP healed      %05d                                                                    "C_RESET"#\n", g->stats.hp_healed);
    printf("#"        "                              Floor:         %02d/10                                                                    "C_RESET"#\n", g->floor);
    printf("#"        "                              Turns taken:   %05d                                                                    "C_RESET"#\n", g->stats.turns_taken);
    printf("#"        "                              Steps:         %05d                                                                    "C_RESET"#\n", g->stats.steps);
    printf("#"        "                              Rooms entered: %03d                                                                      "C_RESET"#\n", g->stats.rooms_entered);
    printf("#"        "                                                                                                                      "C_RESET"#\n");
    printf("#"C_CYAN  "                              [SPACE] Try again . . .                                                                 "C_RESET"#\n");
    printf("#"C_CYAN  "                              [ ESC ] Turn away. . .                                                                  "C_RESET"#\n");
    printf("#"        "                                                                                                                      "C_RESET"#\n");
    printf("#"        "                                                                                                                      "C_RESET"#\n");
    printf("#"        "                                                                                                                      "C_RESET"#\n");
    printf("#"        "______________________________________________________________________________________________________________________"C_RESET"#\n");
    // add stats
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

        case GS_LOSE:
            Screen_Render_Lose(g);
            break;
    }
}


#include <stdio.h>
#include <stdlib.h>

#include "map.h"

void Map_Generate(Map *m)
{
    m->height = MAP_HEIGHT;
    m->width  = MAP_WIDTH;

    int rooms_height = MAP_HEIGHT / ROOM_HEIGHT;
    int rooms_width  = MAP_WIDTH / ROOM_WIDTH;
    int rooms_max = (rooms_height * rooms_width);

    int rooms[rooms_height][rooms_width];

    int start_x = 0; 
    int start_y = 0;
    int end_x = 4;
    int end_y = 2;
    
    /* // Debug
    printf("Room Height: %d\n", rooms_height);
    printf("Room Width: %d\n", rooms_width);
    printf("Room max: %d\n", rooms_max);
    */

    // init rooms 
    for (int ry = 0; ry < rooms_height; ry++)
    {
        for (int rx = 0; rx < rooms_width; rx++)
        {
            rooms[ry][rx] = 0;
        }
    }

    // init vistited rooms
    // init rooms 
    for (int ry = 0; ry < rooms_height; ry++)
    {
        for (int rx = 0; rx < rooms_width; rx++)
        {
            m->visited[ry][rx] = 0;
        }
    }

    // fill map with walls
    for (int ry = 0; ry < MAP_HEIGHT; ry++)
    {
        for(int rx = 0; rx < MAP_WIDTH; rx++)
        {
            m->mapData[ry][rx] = WALL;
        }
    }

    // make a path from start to end
    int x = start_x;
    int y = start_y;
    while (x != end_x || y != end_y)
    {
        rooms[y][x] = 1;

        if(rand() % 2)
        {
            if (x != end_x)
                x += (x < end_x) ? 1 : -1;
            else 
                y += (y < end_y) ? 1 : -1;
        }
        else
        {
            if (y != end_y)
                y += (y < end_y) ? 1 : -1;
            else 
                x += (x < end_x) ? 1 : -1;
        }
    }

    
    // init random rooms
    // TODO CHECK FOR ADJACENT ROOMS
    for (int ry = 0; ry < rooms_height; ry++)
    {
        for(int rx = 0; rx < rooms_width; rx++)
        {
            if (rand() % 100 < 25)
            {
                if(rooms[ry+1])
                rooms[ry][rx] = 1;
            }
        }
    }
    

    // make sure player spawns in room
    rooms[start_y][start_x] = 1;

    // make sure there is an end room
    rooms[end_y][end_x] = 1;

    // carve out the random rooms
    for (int ry = 0; ry < rooms_height; ry++)
    {
        for(int rx = 0; rx < rooms_width; rx++)
        {
            if( rooms[ry][rx])
            {
                CarveRoom(m, rx, ry);
            }
        }
    }

    // add doors
    for (int ry = 0; ry < rooms_height; ry++)
    {
        for (int rx = 0; rx < rooms_width; rx++)
        {
            if (!rooms[ry][rx])
                continue;

            // RIGHT
            if (rx < rooms_width - 1 && rooms[ry][rx + 1])
            {
                int door_x = rx * ROOM_WIDTH + ROOM_WIDTH - 1;
                int door_y = ry * ROOM_HEIGHT + ROOM_HEIGHT / 2;

                m->mapData[door_y][door_x] = DOOR;
            }

            // LEFT
            if (rx > 0 && rooms[ry][rx - 1])
            {
                int door_x = rx * ROOM_WIDTH;
                int door_y = ry * ROOM_HEIGHT + ROOM_HEIGHT / 2;

                m->mapData[door_y][door_x] = DOOR;
            }

            // DOWN
            if (ry < rooms_height - 1 && rooms[ry + 1][rx])
            {
                int door_x = rx * ROOM_WIDTH + ROOM_WIDTH / 2;
                int door_y = ry * ROOM_HEIGHT + ROOM_HEIGHT - 1;

                m->mapData[door_y][door_x] = DOOR;
            }

            // UP
            if (ry > 0 && rooms[ry - 1][rx])
            {
                int door_x = rx * ROOM_WIDTH + ROOM_WIDTH / 2;
                int door_y = ry * ROOM_HEIGHT;

                m->mapData[door_y][door_x] = DOOR;
            }
        }
    }

    // Add random Objects in rooms (enemies, coin, health)
    for (int ry = 0; ry < rooms_height; ry++)
    {
        for (int rx = 0; rx < rooms_width;  rx++)
        {
            if((ry == start_y && rx == start_x)
                || (ry == end_y && rx == end_x))
                continue;

            // Random Chance for spawning 50%
            int do_spawn_obj = rand() % 2;
            if(!rooms[ry][rx] || !do_spawn_obj)
                continue;

            int random = rand() % 10;

            // Random X
            int random_offset = -2 + rand() % 5;
            int obj_x = ((rx*ROOM_WIDTH)  + ROOM_WIDTH / 2) + random_offset;

            // Random Y
            random_offset = -2 + rand() % 5;
            int obj_y = ((ry*ROOM_HEIGHT) + ROOM_HEIGHT / 2) + random_offset;

            int spawn_obj = rand() % 3;
            switch (spawn_obj)
            {
                case 0:
                {
                    m->mapData[obj_y][obj_x] = COIN;
                    break;
                }
                case 1:
                {
                    m->mapData[obj_y][obj_x] = ENEMY;
                    break;
                }
                case 2:
                {
                    m->mapData[obj_y][obj_x] = HEALTH;
                }
                default:
                    continue;
            }
        }
    }

    // Add Stair in end room
    int stair_x = (end_x*ROOM_WIDTH)  + ROOM_WIDTH / 2;
    int stair_y = (end_y*ROOM_HEIGHT) + ROOM_HEIGHT / 2;

    m->mapData[stair_y][stair_x] = STAIR;

}

void CarveRoom(Map *m, int rx, int ry)
{
    int startX = rx * ROOM_WIDTH;
    int startY = ry * ROOM_HEIGHT;

    for (int y = startY + 1; y < startY + ROOM_HEIGHT - 1; y++)
    {
        for(int x = startX + 1; x < startX + ROOM_WIDTH - 1; x++)
        {
            m->mapData[y][x] = FLOOR;
        }
    }
}

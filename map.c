// Generates the map for the floor

#include <stdio.h>
#include <stdlib.h>

#include "map.h"

void Map_Generate(Map *m)
{
    m->height = MAP_HEIGHT;
    m->width  = MAP_WIDTH;

    int rooms_height = MAP_HEIGHT / ROOM_HEIGHT;
    int rooms_width  = MAP_WIDTH / ROOM_WIDTH;
    int rooms_max    = rooms_height * rooms_width;

    m->start_x = 0;
    m->start_y = 0;
    m->end_x = 4;
    m->end_y = 2;

    int start_x = m->start_x; 
    int start_y = m->start_y;
    int end_x = m->end_x;
    int end_y = m->end_y;
    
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
            m->rooms[ry][rx] = 0;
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
        m->rooms[y][x] = 1;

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
    for (int ry = 0; ry < rooms_height; ry++)
    {
        for(int rx = 0; rx < rooms_width; rx++)
        {
            if (rand() % 100 < 50)
            {
                if(
                    (ry > 0              && m->rooms[ry-1][rx]) ||
                    (ry < rooms_height-1 && m->rooms[ry+1][rx]) ||
                    (rx > 0              && m->rooms[ry][rx-1]) ||
                    (rx < rooms_width -1 && m->rooms[ry][rx+1])
                )
                m->rooms[ry][rx] = 1;
            }
        }
    }
    
    // make sure player spawns in room
    m->rooms[start_y][start_x] = 1;

    // make sure there is an end room
    m->rooms[end_y][end_x] = 1;

    // carve out the random rooms
    for (int ry = 0; ry < rooms_height; ry++)
    {
        for(int rx = 0; rx < rooms_width; rx++)
        {
            if(m->rooms[ry][rx])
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
            if (!m->rooms[ry][rx])
                continue;

            // RIGHT
            if (rx < rooms_width - 1 && m->rooms[ry][rx + 1])
            {
                int door_x = rx * ROOM_WIDTH + ROOM_WIDTH - 1;
                int door_y = ry * ROOM_HEIGHT + ROOM_HEIGHT / 2;

                m->mapData[door_y][door_x] = DOOR;
            }

            // LEFT
            if (rx > 0 && m->rooms[ry][rx - 1])
            {
                int door_x = rx * ROOM_WIDTH;
                int door_y = ry * ROOM_HEIGHT + ROOM_HEIGHT / 2;

                m->mapData[door_y][door_x] = DOOR;
            }

            // DOWN
            if (ry < rooms_height - 1 && m->rooms[ry + 1][rx])
            {
                int door_x = rx * ROOM_WIDTH + ROOM_WIDTH / 2;
                int door_y = ry * ROOM_HEIGHT + ROOM_HEIGHT - 1;

                m->mapData[door_y][door_x] = DOOR;
            }

            // UP
            if (ry > 0 && m->rooms[ry - 1][rx])
            {
                int door_x = rx * ROOM_WIDTH + ROOM_WIDTH / 2;
                int door_y = ry * ROOM_HEIGHT;

                m->mapData[door_y][door_x] = DOOR;
            }
        }
    }

    // Add Stair in end room
    int stair_x = (end_x*ROOM_WIDTH)  + ROOM_WIDTH / 2;
    int stair_y = (end_y*ROOM_HEIGHT) + ROOM_HEIGHT / 2;

    m->mapData[stair_y][stair_x] = STAIR;

    // Add Merchant
    int merchant_x = start_x + ROOM_WIDTH - 2;
    int merchant_y = start_y + 1;

    m->mapData[merchant_y][merchant_x] = MERCHANT;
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

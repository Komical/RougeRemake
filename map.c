#include <stdio.h>

#include "map.h"

// Map
#define MAP_HEIGHT  24
#define MAP_WIDTH   80

void Map_Generate(Map *m)
{
    m->height = MAP_HEIGHT;
    m->width  = MAP_WIDTH;
    
    for (int y = 0; y < MAP_HEIGHT; y++)
    {
        for(int x = 0; x < MAP_WIDTH; x++)
        {
            m->mapData[y][x] = '.';
        }
    }
}
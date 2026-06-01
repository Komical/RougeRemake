#ifndef MAP_H
#define MAP_H

// Map
#define MAP_HEIGHT  24
#define MAP_WIDTH   80

// Elements
#define WALL    '#'
#define FLOOR   '`'
#define DOOR    '+'
#define COIN    '*'
#define ENEMY   'E'

typedef struct 
{
    int height;
    int width;
    char mapData[MAP_HEIGHT][MAP_WIDTH];
} Map;

void Map_Generate(Map *m);
void CarveRoom(Map *m, int rx, int ry);

#endif
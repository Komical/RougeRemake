#ifndef MAP_H
#define MAP_H

// Map
#define MAP_HEIGHT  24
#define MAP_WIDTH   80

// Rooms 
#define ROOM_HEIGHT 8
#define ROOM_WIDTH 16

// Elements
#define WALL    ' '
#define FLOOR   '`'
#define DOOR    '/'
#define COIN    '*'
#define HEALTH  '+'
#define ENEMY   'E'
#define STAIR   '^'

typedef struct 
{
    int height;
    int width;
    char mapData[MAP_HEIGHT][MAP_WIDTH];
    int visited[ROOM_HEIGHT][ROOM_WIDTH];
} Map;

void Map_Generate(Map *m);
void CarveRoom(Map *m, int rx, int ry);

#endif
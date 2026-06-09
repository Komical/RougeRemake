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
#define MERCHANT 'M'

typedef struct 
{
    char mapData[MAP_HEIGHT][MAP_WIDTH];

    int height;
    int width;
    int rooms[MAP_HEIGHT/ROOM_HEIGHT][MAP_WIDTH/ROOM_WIDTH];
    int visited[MAP_HEIGHT/ROOM_HEIGHT][MAP_WIDTH/ROOM_WIDTH];

    int start_x;
    int start_y;
    int end_x;
    int end_y;
    
} Map;

void Map_Generate(Map *m);
void CarveRoom(Map *m, int rx, int ry);

#endif
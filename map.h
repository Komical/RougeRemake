#ifndef MAP_H
#define MAP_H

#define MAP_HEIGHT  24
#define MAP_WIDTH   80

typedef struct 
{
    int height;
    int width;
    char mapData[MAP_HEIGHT][MAP_WIDTH];
} Map;

void Map_Generate(Map *m);

#endif
#ifndef PLAYER_H
#define PLAYER_H

typedef struct 
{
    int x;
    int y;
} Player;

void Player_Init(Player *p, int x, int y);
void Player_Move(Player *p, int dx, int dy);

#endif
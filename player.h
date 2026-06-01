#ifndef PLAYER_H
#define PLAYER_H

typedef struct 
{
    int x;
    int y;
    int prev_x;
    int prev_y;
} Player;

void Player_Init(Player *p, int x, int y);
void Player_Move(Player *p, int dx, int dy);
void Player_Invalid_Move(Player *p);

#endif
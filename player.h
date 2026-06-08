#ifndef PLAYER_H
#define PLAYER_H

typedef struct 
{
    int x;
    int y;
    int prev_x;
    int prev_y;

    int xp;
    int max_xp;
    int level; 

    int strength;

    int health;
    int max_health;

    int gold;
    int defense;
} Player;

Player Player_Init();
void Player_Place(Player *p, int x, int y);
void Player_Move(Player *p, int dx, int dy);
void Player_Invalid_Move(Player *p);
void Player_Gain_Health(Player *p, int amt);
void Player_Level_Up(Player *p);
void Player_Gain_Xp(Player *p, int amt);


#endif
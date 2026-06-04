#ifndef ENEMY_H
#define ENEMY_H

// add enemy types

typedef struct 
{
    
    int x;
    int y;
    int prev_x;
    int prev_y;

    int health;
    int max_health;

    char symbol;

} Enemy;

Enemy Enemy_Spawn(int x, int y);
void Enemy_Death(Enemy *e);
void Enemy_Place(Enemy *e, int x, int y);
void Enemy_Move(Enemy *e, int dx, int dy);
void Enemy_Invalid_Move(Enemy *e);

#endif
#ifndef ENEMY_H
#define ENEMY_H

#define PATTERN_SIZE 8

// add enemy types
#define ENEMY_WIZARD 1
#define ENEMY_SPIDER 2
#define ENEMY_SKULL  3

typedef enum
{
    ATK,
    DEF,
    SCALE
} ENEMY_MOVES;

typedef struct 
{
    int x;
    int y;
    int prev_x;
    int prev_y;

    int health;
    int max_health;

    int strength;
    int scale;

    int defense;

    int type;

    char name[16];
    char symbol;

    int turn_pattern[8];
    int current_turn;

    int num_turn;
} Enemy;

Enemy Enemy_Spawn(int x, int y, int type);
void Enemy_Death(Enemy *e);
void Enemy_Place(Enemy *e, int x, int y);
void Enemy_Move(Enemy *e, int dx, int dy);
void Enemy_Invalid_Move(Enemy *e);

#endif
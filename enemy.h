#ifndef ENEMY_H
#define ENEMY_H

#define PATTERN_SIZE 8

// enemy types
typedef enum
{
    // Floor 1 - 3
    ENEMY_SPIDER,
    ENEMY_SKULL,
    ENEMY_GOBLIN,
    // floor 4 - 6
    ENEMY_WOLF,
    ENEMY_KNIGHT,
    ENEMY_TANKER,
    // floor 7 - 10
    ENEMY_ASSASSIN,
    ENEMY_PALADIN,
    ENEMY_WIZARD
    
}EnemyType;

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

Enemy Enemy_Spawn(int x, int y, int floor, EnemyType type);
void Enemy_Death(Enemy *e);
void Enemy_Place(Enemy *e, int x, int y);
void Enemy_Move(Enemy *e, int dx, int dy);
void Enemy_Invalid_Move(Enemy *e);
void Enemy_Impatient(Enemy *e);

#endif
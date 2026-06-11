#ifndef MESSAGELOG_H
#define MESSAGELOG_H

#define MSG_COUNT 5
#define MSG_COUNT_COMBAT 5
#define MSG_COUNT_MAP 3
#define MSG_SIZE 256

typedef struct
{
    char msgs[MSG_COUNT][MSG_SIZE];
    int next;  // slot where next msg will be written
    int count; // how many valid msgs are stored
}MessageLog;

MessageLog MessageLog_Init();
void Msg_Add(MessageLog *log, const char *msg);
const char *Msg_Get(MessageLog *log, int age);

#endif
#include <stdio.h>
#include <string.h>

#include "messagelog.h"

MessageLog MessageLog_Init()
{
    MessageLog log;

    log.next = 0;
    log.count = 0;

    for (int i = 0; i < MSG_COUNT; i++)
    {
        snprintf(log.msgs[i], MSG_SIZE, ". . .") ;
    }


    return log;
}

void Msg_Add(MessageLog *log, const char *msg)
{
    snprintf(log->msgs[log->next], MSG_SIZE, "%s", msg);

    log->next = (log->next + 1) % MSG_COUNT;

    if (log->count < MSG_COUNT)
    {
        log->count++;
    }
}

const char *Msg_Get(MessageLog *log, int age)
{
    int i = (log->next - 1 - age + MSG_COUNT) % MSG_COUNT;

    return log->msgs[i];
}
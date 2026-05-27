#include <stdio.h>
#include <conio.h>  // keyboard polling

#include "input.h"

char Input_Handle()
{
    if(_kbhit())
        return _getch();
    return 0;
}
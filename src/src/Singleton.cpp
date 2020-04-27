#include "Singleton.h"

//static Windows wins;
Singleton* Singleton::getInstance()
{
    static Singleton instance;

    return &instance;
}
Windows* Singleton::windows()
{

    static Singleton* inst = Singleton::getInstance();
    Windows win = inst->wins;
    return &win;
}

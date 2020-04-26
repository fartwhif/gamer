#ifndef COMMON_H
#define COMMON_H

//#include <cstdlib>
#include <iostream>
#include <unistd.h>
#include <time.h>
#include <stdarg.h>
#include <sstream>
#include <string>
#include <mysqlx/xdevapi.h>
#include <netinet/in.h>
#include <resolv.h>
#include <ncurses.h>
#include <unistd.h>
#include "Singleton.h"


#ifdef WINDOWS
#include <windows.h>
#include <conio.h>
#else
#include <stdio.h>
#include <sys/select.h>
#include <termios.h>
#include <sys/ioctl.h>
#endif

using namespace std;
using namespace mysqlx::abi2::r0;

class GameCommon
{
public:
    static int Sleep(long miliseconds);

    static void HideCursor();
    static void ShowCursor();
    static int GetLastInput();
    static void DrawBoxOutline(const char* menu, int xOrigin, int yOrigin, int width, int height, const char * xCh, const char * yCh);
    static bool GetDatabaseSession(Session **session, Schema **db, std::string *error);
    static void GetHighScores(const char* game);
    static void NextString(char* buff, const int len);
protected:

private:
};

#endif // COMMON_H

#ifndef WINDOWS_H_INCLUDED
#define WINDOWS_H_INCLUDED

#include <iostream>
#include <map>
#include <string>
#include <iterator>
#include <ncurses.h>



#define y0 0
#define x0 0

class Windows
{
public:
    Windows();
    WINDOW* Get(const char* name);
    WINDOW* Set(const char* name, WINDOW* win);
    void PrintToCoordinates(const char* win, int x, int y, const char *format, ...);
    int PrintToCoordinates(const char* win, int x, int y, bool centered, int screenWidth, const char *format, ...);
    void DrawBox(const char* win, int xOrigin, int yOrigin, int width, int height, bool outline, bool fill, const char * chTopBot, const char * chLefRig, const char * chFill);
    void TermInit();
    void TermAdjust();
    void TermDimensions(int &h, int &w);
    void WinDimensions(const char* _win, int &h, int &w);
    void NewWin(const char* win, int &h, int &w);
    void WinClear(const char* win);
    int GetLastInput(const char* win);
    void DrawBorder(const char* _win);
protected:

private:
};



#endif // WINDOWS_H_INCLUDED

#include <iostream>
#include <map>
#include <string>
#include <iterator>
#include <ncurses.h>
#include "Windows.h"
#include "GameCommon.h"

#define y0 0
#define x0 0

std::map<std::string, WINDOW*> myWindows;
std::map<std::string, WINDOW*>::iterator myWindowIterator;
int TermMaxWidth, TermMaxHeight;
int TermActualWidth, TermActualHeight;

void Windows::WinDimensions(const char* _win, int &h, int &w)
{
    WINDOW* win = Windows::Get(_win);
    getmaxyx(win, w, h);
}

int Windows::GetLastInput(const char* win)
{
    int ch = wgetch(Windows::Get(win));

    if (ch != ERR)
    {
        ungetch(ch);
        return ch;
    }
    else
    {
        return -1;
    }
}

void Windows::TermDimensions(int &h, int &w)
{
    getmaxyx(stdscr, h, w);
}

void Windows::WinClear(const char* win)
{
    wrefresh(Windows::Get(win));
}

void Windows::TermAdjust()
{
    TermDimensions(TermMaxHeight, TermMaxWidth);
    TermActualWidth = TermMaxWidth;
    TermActualHeight = TermMaxHeight;
    //TermActualWidth = min(MenuWidth, TermMaxWidth);
    //TermActualHeight = min(MenuHeight, TermMaxHeight);
}

void Windows::NewWin(const char* win, int &h, int &w)
{
    GameCommon::NextString(win, 10);
    WINDOW* _win = newwin(TermActualHeight, TermActualWidth, y0, x0);
    Windows::Set(win, _win);
}

void Windows::TermInit()
{
    std::string initScrError = "";
    try
    {
        initscr();
        cbreak();
        noecho();
        keypad(stdscr, TRUE);
        nodelay(stdscr, TRUE);
        TermAdjust();
        clear();
    }
    catch (const runtime_error& err)
    {
        initScrError.append(err.what());
    }
    catch (...)
    {
        initScrError.append("Got an exception!");
    }
    if (initScrError.length() > 0)
    {
        cout << initScrError;
        while(1)
        {
            GameCommon::Sleep(100);
        }
    }
}

WINDOW* Windows::Set(const char* name, WINDOW* win)
{
    myWindowIterator = myWindows.find(name);
    if(myWindowIterator != myWindows.end())
    {
        myWindows.insert(std::pair<std::string, WINDOW*>(name, win));
        return win;
    }
    else
    {
        myWindows[name] = win;
        return win;
    }

};
WINDOW* Windows::Get(const char* name)
{
    int i = myWindows.at(name);
    if (i < 0)
    {
        return nullptr;
    }
    else
    {
        return myWindows[name];
    }
};

int Windows::PrintToCoordinates(const char* win, int x, int y, bool centered, int screenWidth, const char *format, ...)
{

    char buffer[256];
    va_list args;
    va_start (args, format);
    vsprintf (buffer,format, args);
    std::string p = buffer;
    va_end (args);
    int sideSpace = 0;
    if (centered)
    {
        sideSpace = screenWidth - p.length() + 1;
        sideSpace /= 2;
    }
    Windows::PrintToCoordinates(win, sideSpace + x, y, "%s", p.c_str());
    return sideSpace;
}
//https://stackoverflow.com/a/1670910/6620171
void Windows::PrintToCoordinates(const char* _win, int x, int y, const char *format, ...)
{
    va_list args;
    va_start(args, format);
    char buffer[256];
    int p = vsprintf (buffer, format, args);
    WINDOW* win = Windows::Get(_win);
    mvwaddnstr(win, y, x, buffer, p);
    va_end(args);
}
void Windows::DrawBorder(const char* _win)
{
    WINDOW* win = Windows::Get(_win);
    wborder(win,0,0,0,0,0,0,0,0);
}
void Windows::DrawBox(const char* menu, int xOrigin, int yOrigin, int width, int height, bool outline, bool fill, const char * chTopBot, const char * chLefRig, const char * chFill)
{
    if (outline)
    {
        //draw top
        for (int i = xOrigin; i < width + 1; i++)
        {
            this->PrintToCoordinates(menu, i, 0, chTopBot);
        }
        //draw bottom
        for (int i = xOrigin; i < width + 1; i++)
        {
            this->PrintToCoordinates(menu, i, height + 1, chTopBot);
        }
        //draw left side
        for (int i = yOrigin; i < height + 2; i++)
        {
            this->PrintToCoordinates(menu, 0, i, chLefRig);
        }
        //draw right side
        for (int i = yOrigin; i < height + 2; i++)
        {
            this->PrintToCoordinates(menu, width + 1, i, chLefRig);
        }
    }
    if (fill)
    {
        for (int x = xOrigin + 1; x < width + xOrigin + 1; x++)
        {
            for (int y = yOrigin + 1; y < height + yOrigin - 2; y++)
            {
                this->PrintToCoordinates(menu, x, y, chFill);
            }
        }
    }
}

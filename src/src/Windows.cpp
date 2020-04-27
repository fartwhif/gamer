#include <iostream>
#include <queue>
#include <map>
#include <string>
#include <iterator>
#include <ncurses.h>
#include "Windows.h"
#include "GameCommon.h"
#include "kbhit2.h"

#define y0 0
#define x0 0

std::map<std::string, WINDOW*> myWindows;
std::map<std::string, WINDOW*>::iterator myWindowIterator;
int TermMaxWidth, TermMaxHeight;
int TermActualWidth, TermActualHeight;

void Windows::WinRefresh(const char* _win){
    wrefresh(Singleton::windows()->Get(_win));
}

void Windows::WinDimensions(const char* _win, int &h, int &w)
{
    WINDOW* win = Windows::Get(_win);
    getmaxyx(win, w, h);
}

int Windows::GetLastInput(const char* win)
{
    int kbhit = 0;
    struct timeval tv;
    fd_set read_fd;
    /* Do not wait at all, not even a microsecond */
    tv.tv_sec=0;
    tv.tv_usec=0;
    /* Must be done first to initialize read_fd */
    FD_ZERO(&read_fd);
    /* Makes select() ask if input is ready:
     * 0 is the file descriptor for stdin    */
    FD_SET(0,&read_fd);
    /* The first parameter is the number of the
     * largest file descriptor to check + 1. */
    if(select(1, &read_fd,NULL, /*No writes*/NULL, /*No exceptions*/&tv) == -1)
    {
        kbhit = -1;  /* An error occured */
    }
    else
    {
        /*  read_fd now holds a bit map of files that are
         * readable. We test the entry for the standard
         * input (file 0). */

        if(FD_ISSET(0,&read_fd))
            /* Character pending on stdin */
            kbhit = 1;
        else
            /* no characters were pending */
            kbhit = 0;
    }
    if (kbhit == 0)
    {
        return -1;
    }
    std::deque<int> pressedKeys;
    int c;
    while ((c = getch()) != ERR)
        pressedKeys.push_front(c);
    if (pressedKeys.empty())
    {
        return -1;
    }
    else
    {
        std::deque<int>:: iterator it;
        for (it = pressedKeys.begin(); it != pressedKeys.end(); ++it)
            c = *it;
        pressedKeys.clear();
        return c;
    }
//
//    int ch2 = -1;
//    while(true)
//    {
//        int ch = wgetch(Windows::Get(win));
//        if (ch == ERR)
//        {
//            //ungetch(ch);
//            return ch2;
//        }
//        else
//        {
//            ch2 = ch;
//        }
//    }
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
    leaveok(_win, true);
    Windows::Set(win, _win);
}

void Windows::TermInit()
{
    std::string initScrError = "";
    try
    {
        initscr();
        clear();
        noecho();
        cbreak();
        keypad(stdscr, TRUE);
        nodelay(stdscr, TRUE);
        curs_set(0);
        TermAdjust();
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

    wredrawln(win, y, 1);

    //int wredrawln(WINDOW *win, int beg_line, int num_lines);

    //Singleton::windows()->WinRefresh(winName.c_str());

}
void Windows::DrawBorder(const char* _win)
{
    WINDOW* win = Windows::Get(_win);
    wborder(win,0,0,0,0,0,0,0,0);
}




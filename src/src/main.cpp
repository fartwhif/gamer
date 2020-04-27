#include "GameCommon.h"
#include "wiggler.h"

Session* dbSession;
Schema* dbSchema;

std::string initials = "";

void initDb()
{
    std::string error;
    if (!GameCommon::GetDatabaseSession(&dbSession, &dbSchema, &error))
    {
        //GameCommon::PrintToCoordinates(menu, 1, 2, true, MenuWidth, "%s", error.c_str());
        while(true)
        {
            GameCommon::Sleep(100);
        }
    }
}




#define GRASS     ' '
#define EMPTY     '.'
#define WATER     '~'
#define MOUNTAIN  '^'
#define PLAYER    '*'

std::string win;
int MenuWidth = 50; //width of the terminal
int MenuHeight = 25; //height of the terminal

Singleton::Singleton()
{}

int main()
{
    char keyCh;
    int key = -1;

    Singleton::windows()->TermInit();
    const char _win[] = "          ";
    Singleton::windows()->NewWin(_win, MenuHeight, MenuWidth);
    win = std::string(_win);
    Wiggler* wiggler = new Wiggler(win.c_str());
    wiggler->wiggle();

//    //Singleton::windows()->PrintToCoordinates(win, 2, 4, win);
//
////    for (int y = 0; y < 10; y++) {
////        mvhline(y, 0, PLAYER, 10);
////    }
//
//    while(true)
//    {
//        //GameCommon::PrintToCoordinates(menu, 1, 1, "%c", keyCh);
//        key = Singleton::windows()->GetLastInput(win);
//        if (key != -1)
//        {
//            keyCh = key;
//            Singleton::windows()->MenuClear(win);
//            Singleton::windows()->PrintToCoordinates(win, 2, 4, "%c", keyCh);
//        }
//        Singleton::windows()->TermAdjust();
//        GameCommon::Sleep(500);
//        refresh();
//    }
//    return;
//    Singleton::windows()->DrawBox("menu", 0, 0, MenuWidth, MenuHeight, true, true, "-", "|", " ");
//    initDb();
//    Singleton::windows()->PrintToCoordinates("menu", 1, 2, true, MenuWidth, "%s", "Welcome! Input your initials then strike ENTER");
//    int offset = Singleton::windows()->PrintToCoordinates("menu", 1, 4, true, MenuWidth, "%s", "Initials: .___.");
//
//    int keyCnt = 0;
//    while(true)
//    {
//        //int key = -1;
//        char keyCh;
//        key = GameCommon::GetLastInput();
//        if (key != -1)
//        {
//            if (key == 10 && keyCnt == 3)
//            {
//                break;
//            }
//            else
//            {
//                if (key == 127 && keyCnt > 0)
//                {
//                    keyCnt--;
//                    initials.erase(keyCnt, 1);
//                    Singleton::windows()->PrintToCoordinates("menu", offset + 12 + keyCnt, 4, "%s", "_");
//                }
//                else if (keyCnt < 3)
//                {
//
//                    keyCh = key;
//                    keyCh = toupper(keyCh);
//                    if (keyCh > 64 && keyCh < 91)
//                    {
//                        keyCnt++;
//                        initials += keyCh;
//                        Singleton::windows()->PrintToCoordinates("menu", offset + 11 + keyCnt, 4, "%c", keyCh);
//                    }
//                }
//            }
//        }
//    }
//    std::string welcomeBanner = "Welcome " + initials + ". Please choose a game!\n";
//    Singleton::windows()->DrawBox("menu", 0, 0, MenuWidth, MenuHeight, true, true, "-", "|", " ");
//    Singleton::windows()->PrintToCoordinates("menu", 1, 2, true, MenuWidth, "%s", welcomeBanner.c_str());
//



    while(true)
    {
        GameCommon::Sleep(100);
    }
}

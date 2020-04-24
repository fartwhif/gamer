#include "GameCommon.h"

Session* dbSession;
Schema* dbSchema;
int MenuWidth = 50; //width of the terminal
int MenuHeight = 25; //height of the terminal
std::string initials = "";

void initDb()
{
    std::string error;
    if (!GameCommon::GetDatabaseSession(&dbSession, &dbSchema, &error))
    {
        GameCommon::PrintToCoordinates(1, 2, true, MenuWidth, "%s", error.c_str());
        while(true)
        {
            GameCommon::Sleep(100);
        }
    }
}

void InitScreen(){
    std::string initScrError = "";
    try
    {
        initscr();
        cbreak();
        noecho();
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

int main()
{
    InitScreen();
    GameCommon::DrawBox(0, 0, MenuWidth, MenuHeight, true, true, "-", "|", " ");
    initDb();
    GameCommon::PrintToCoordinates(1, 2, true, MenuWidth, "%s", "Welcome! Input your initials then strike ENTER");
    int offset = GameCommon::PrintToCoordinates(1, 4, true, MenuWidth, "%s", "Initials: .___.");

    int keyCnt = 0;
    while(true)
    {
        int key = -1;
        char keyCh;
        key = GameCommon::GetLastInput();
        if (key != -1)
        {
            if (key == 10 && keyCnt == 3)
            {
                break;
            }
            else
            {
                if (key == 127 && keyCnt > 0)
                {
                    keyCnt--;
                    initials.erase(keyCnt, 1);
                    GameCommon::PrintToCoordinates(offset + 12 + keyCnt, 4, "%s", "_");
                }
                else if (keyCnt < 3)
                {

                    keyCh = key;
                    keyCh = toupper(keyCh);
                    if (keyCh > 64 && keyCh < 91)
                    {
                        keyCnt++;
                        initials += keyCh;
                        GameCommon::PrintToCoordinates(offset + 11 + keyCnt, 4, "%c", keyCh);
                    }
                }
            }
        }
    }
    std::string welcomeBanner = "Welcome " + initials + ". Please choose a game!\n";
    GameCommon::DrawBox(0, 0, MenuWidth, MenuHeight, true, true, "-", "|", " ");
    GameCommon::PrintToCoordinates(1, 2, true, MenuWidth, "%s", welcomeBanner.c_str());




    while(true)
    {
        GameCommon::Sleep(100);
    }
}

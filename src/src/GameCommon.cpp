#include "GameCommon.h"

extern "C"
{
    bool GameCommon::GetDatabaseSession(Session **session, Schema **db, std::string *error)
    {
        try
        {
            *session = &Session("mysqlx://gamer:FhHzHDxuhwikeEtBeQ0g@192.168.1.10:33160/gamer?ssl-mode=disabled");
            *db = &(*session)->getSchema("gamer");
        }
        catch (const Error &err)
        {
            error->append(err.what());
        }
        catch (const runtime_error& err)
        {
            error->append(err.what());
        }
        catch (...)
        {
            error->append("Got an exception!");
        }
        if (error->length() > 0)
        {
            return false;
        }
        return true;
    }
    void GameCommon::NextString(char* buffer, const int len)
    {
        ///https://stackoverflow.com/a/440240/6620171
        static const char alphanum[] =
            "0123456789"
            "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
            "abcdefghijklmnopqrstuvwxyz";

        for (int i = 0; i < len; ++i)
        {
            buffer[i] = alphanum[rand() % (sizeof(alphanum) - 1)];
        }

        buffer[len] = 0;
    }
    void GameCommon::GetHighScores(const char* game)
    {
        std::string finalError = "";
        try
        {
            Session sess("mysqlx://gamer:FhHzHDxuhwikeEtBeQ0g@192.168.1.10:33160/gamer?ssl-mode=disabled");
            Schema db= sess.getSchema("gamer");
            Table myTable = db.getTable("score");


            RowResult myRows = myTable.select("*")
                               .where("gamer = :prm1")
                               .bind("prm1", game)
                               .execute();

            Row row;
            while ((row = myRows.fetchOne()))
            {
                cout <<" id   : " << row[0] <<endl;
                cout <<" gamer: " << row[1] <<endl;
                cout <<" game : " << row[2] <<endl;
                cout <<" score: " << row[3] <<endl;
            }
        }
        catch (const runtime_error& err)
        {
            finalError = err.what();
        }
        catch (const mysqlx::Error &err)
        {
            finalError = err.what();
        }
        catch (...)
        {
            finalError = "Got an exception!";
        }
        if (finalError.length() > 0)
        {
            cout << finalError << "\n";
        }
        else
        {
            cout << "no errors!" << "\n";
        }
    }
    //https://stackoverflow.com/a/33412960/6620171
    int GameCommon::Sleep(long miliseconds)
    {
        struct timespec req, rem;

        if(miliseconds > 999)
        {
            req.tv_sec = (int)(miliseconds / 1000);                            /* Must be Non-Negative */
            req.tv_nsec = (miliseconds - ((long)req.tv_sec * 1000)) * 1000000; /* Must be in range of 0 to 999999999 */
        }
        else
        {
            req.tv_sec = 0;                         /* Must be Non-Negative */
            req.tv_nsec = miliseconds * 1000000;    /* Must be in range of 0 to 999999999 */
        }
        return nanosleep(&req, &rem);
    }


#ifdef WINDOWS

    void GameCommon::PrintToCoordinates(menu, int x, int y, const char *format, ...)
    {
        va_list args;
        va_start(args, format);
        COORD coord;
        coord.X = x;
        coord.Y = y;
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
        va_start(args, format);
        vprintf(format, args);
        va_end(args);
        fflush(stdout);
    }
    //https://stackoverflow.com/a/30126700/6620171
    void GameCommon::HideCursor()
    {
        HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
        CONSOLE_CURSOR_INFO info;
        info.dwSize = 100;
        info.bVisible = FALSE;
        SetConsoleCursorInfo(consoleHandle, &info);
    }
    void GameCommon::ShowCursor()
    {
        HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
        CONSOLE_CURSOR_INFO info;
        info.dwSize = 100;
        info.bVisible = TRUE;
        SetConsoleCursorInfo(consoleHandle, &info);
    }
    int GameCommon::GetLastInput()
    {
        int key = -1;
        while (kbhit() != 0)
        {
            key = getch();
        }
        return key;
    }

#else




#endif
}

#include "GameCommon.h"

using namespace std;
using namespace mysqlx::abi2::r0;

extern "C"
{
    bool GameCommon::GetDatabaseSession(Session **session, Schema **db, std::string *error)
    {
        try
        {
            *session = &Session("mysqlx://gamer:FhHzHDxuhwikeEtBeQ0g@192.168.1.10:33160/gamer?ssl-mode=disabled");
            *db = &(*session)->getSchema("gamer");
        }
        catch (const runtime_error& err)
        {
            error->append(err.what());
        }
        catch (const Error &err)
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
    void GameCommon::GetHighScores(const char* game)
    {
        std::string finalError = "";
        using namespace mysqlx::abi2::r0;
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
            using namespace std;
            finalError = err.what();
        }
        catch (const mysqlx::Error &err)
        {
            using namespace std;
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
    void GameCommon::DrawBox(int xOrigin, int yOrigin, int width, int height, bool outline, bool fill, const char * chTopBot, const char * chLefRig, const char * chFill)
    {
        if (outline)
        {
            //draw top
            for (int i = xOrigin; i < width + 1; i++)
            {
                GameCommon::PrintToCoordinates(i, 0, chTopBot);
            }
            //draw bottom
            for (int i = xOrigin; i < width + 1; i++)
            {
                GameCommon::PrintToCoordinates(i, height + 1, chTopBot);
            }
            //draw left side
            for (int i = yOrigin; i < height + 2; i++)
            {
                GameCommon::PrintToCoordinates(0, i, chLefRig);
            }
            //draw right side
            for (int i = yOrigin; i < height + 2; i++)
            {
                GameCommon::PrintToCoordinates(width + 1, i, chLefRig);
            }
        }
        if (fill)
        {
            for (int x = xOrigin + 1; x < width + xOrigin + 1; x++)
            {
                for (int y = yOrigin + 1; y < height + yOrigin - 2; y++)
                {
                    GameCommon::PrintToCoordinates(x, y, chFill);
                }
            }
        }
    }
    void GameCommon::ClearScreen(int width, int height, const char * ch)
    {
        for (int x = 0; x < width; x++)
        {
            for (int y = 0; y < height; y++)
            {
                GameCommon::PrintToCoordinates(x, y, ch);
            }
        }
    }

#ifdef WINDOWS

    void GameCommon::PrintToCoordinates(int x, int y, const char *format, ...)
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

    static char getch(void)
    {
        //assumes canonical mode terminal setting is OFF
        char buf = 0;
        fflush(stdout);
        if(read(0, &buf, 1) < 0)
            perror("read()");
        return buf;
    }
    /**
     Linux (POSIX) implementation of _kbhit().
     Morgan McGuire, morgan@cs.brown.edu
     */
    static int _kbhit()
    {
        static const int STDIN = 0;
        static bool initialized = false;

        if (! initialized)
        {
            // Use termios to turn off line buffering
            termios term;
            tcgetattr(STDIN, &term);
            term.c_lflag &= ~ICANON; //CANONICAL OFF
            term.c_lflag &= ~ECHO;   //ECHO OFF
            tcsetattr(STDIN, TCSANOW, &term);
            setbuf(stdin, NULL);
            initialized = true;
        }

        int bytesWaiting;
        ioctl(STDIN, FIONREAD, &bytesWaiting);
        return bytesWaiting;
    }
    int GameCommon::GetLastInput()
    {
        int key = -1;
        while (_kbhit() != 0)
        {
            key = getch();
        }
        return key;
    }
    int GameCommon::PrintToCoordinates(int x, int y, bool centered, int screenWidth, const char *format, ...)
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
        GameCommon::PrintToCoordinates(sideSpace + x, y, "%s", p.c_str());
        return sideSpace;
    }
//https://stackoverflow.com/a/1670910/6620171
    void GameCommon::PrintToCoordinates(int x, int y, const char *format, ...)
    {
        //linux topleft origin is 1,0
        x = x + 1;
        y = y + 1;
        va_list args;
        va_start(args, format);
        printf("\033[%d;%dH", y, x);
        vprintf(format, args);
        va_end(args);
        fflush(stdout);
    }
//https://stackoverflow.com/a/55313602/6620171
    void GameCommon::HideCursor()
    {
        printf("\e[?25l");
    }
    void GameCommon::ShowCursor()
    {
        printf("\e[?25h");
    }

#endif
}

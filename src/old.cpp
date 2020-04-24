//    static char _getch(void)
//    {
//        //assumes canonical mode terminal setting is OFF
//        char buf = 0;
//        fflush(stdout);
//        if(read(0, &buf, 1) < 0)
//            perror("read()");
//        return buf;
//    }
//    /**
//     Linux (POSIX) implementation of _kbhit().
//     Morgan McGuire, morgan@cs.brown.edu
//     */
//    static int _kbhit()
//    {
//        static const int STDIN = 0;
//        static bool initialized = false;
//
//        if (! initialized)
//        {
//            // Use termios to turn off line buffering
//            termios term;
//            tcgetattr(STDIN, &term);
//            term.c_lflag &= ~ICANON; //CANONICAL OFF
//            term.c_lflag &= ~ECHO;   //ECHO OFF
//            tcsetattr(STDIN, TCSANOW, &term);
//            setbuf(stdin, NULL);
//            initialized = true;
//        }
//
//        int bytesWaiting;
//        ioctl(STDIN, FIONREAD, &bytesWaiting);
//        return bytesWaiting;
//    }
//    int GameCommon::GetLastInput()
//    {
//        int key = -1;
//        while (_kbhit() != 0)
//        {
//            key = getch();
//        }
//        return key;
//    }
//    int GameCommon::PrintToCoordinates(int x, int y, bool centered, int screenWidth, const char *format, ...)
//    {
//
//        char buffer[256];
//        va_list args;
//        va_start (args, format);
//        vsprintf (buffer,format, args);
//        std::string p = buffer;
//        va_end (args);
//        int sideSpace = 0;
//        if (centered)
//        {
//            sideSpace = screenWidth - p.length() + 1;
//            sideSpace /= 2;
//        }
//        GameCommon::PrintToCoordinates(sideSpace + x, y, "%s", p.c_str());
//        return sideSpace;
//    }
////https://stackoverflow.com/a/1670910/6620171
//    void GameCommon::PrintToCoordinates(int x, int y, const char *format, ...)
//    {
//        //linux topleft origin is 1,0
//        x = x + 1;
//        y = y + 1;
//        va_list args;
//        va_start(args, format);
//        printf("\033[%d;%dH", y, x);
//        vprintf(format, args);
//        va_end(args);
//        fflush(stdout);
//    }

#ifndef DEFINES_CPP_INCLUDED
#define DEFINES_CPP_INCLUDED

enum Direction
{
    Right,
    Down,
    Left,
    Up
};

#ifdef WINDOWS

#define UP 72
#define DN 80
#define LF 75
#define RT 77
#define W  119
#define S  115
#define A  97
#define _D  100
#define SB 32
#define F5 63
#define TERMINAL_OFFSET_X 0
#define TERMINAL_OFFSET_Y 0
#define FIELD_OFFSET_X    0
#define FIELD_OFFSET_X1   0
#define FIELD_OFFSET_Y    0
#define FIELD_OFFSET_Y1   0
#define FIELD_OFFSET_Y2   0
#else

#define UP 65
#define DN 66
#define LF 68
#define RT 67
#define W  119
#define S  115
#define A  97
#define _D  100
#define SB 32
#define F5 126
#define TERMINAL_OFFSET_X 0
#define TERMINAL_OFFSET_Y 0
#define FIELD_OFFSET_X   0
#define FIELD_OFFSET_X1  0
#define FIELD_OFFSET_Y   0
#define FIELD_OFFSET_Y1  0
#define FIELD_OFFSET_Y2  0
#endif

#endif // DEFINES_CPP_INCLUDED

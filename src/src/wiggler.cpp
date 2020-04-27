#include <cstdlib>
#include <iostream>
#include <unistd.h>
#include "Defines.cpp"
#include "BodySegment.h"
#include "FoodParticle.h"
#include "GameCommon.h"
#include "wiggler.h"


bool sound = false;
bool drawFood = false;
bool moarFood = false;
bool boom = false; //game over animation is in progress
bool in_play = false; //whether or not the game is active
int maxWidth = 50; //width of the terminal
int maxHeight = 25; //height of the terminal
int length = 10; //number of snake segments
int key = -1; //keyboard key
int prevkey = -1; //keyboard key
int growth_remaining = 4; //length to be added to the snake over frames
int food_nutrition = 4; //the amount of length the next particle will cause the snake to grow
long speed = 100; //time to sleep between frames
Direction dir = Direction::Right; //direction of the snake
struct BodySegment* wiggler = NULL; //the snake
struct BodySegment* wiggler_head = NULL; //the snake
struct BodySegment* wiggler_tail = NULL; //the snake
struct FoodParticle* food = NULL; //the next particle of food to be gobbled up by the snake
std::string charHead = "O";
std::string charClear = " ";
std::string charFood = "X";
std::string charFieldTopBottom = "-";
std::string charFieldLeftRight = "|";


std::string winName = "wiggler";




void draw_field()
{
    Singleton::windows()->WinDimensions(winName.c_str(), maxWidth, maxHeight);
    Singleton::windows()->DrawBorder(winName.c_str());
}
void set_direction()
{
    if (key != prevkey)
    {
        if ((dir != Direction::Up && dir != Direction::Down) && (key == UP || key == W))
        {
            dir = Direction::Up;
        }
        else if ((dir != Direction::Down && dir != Direction::Up) && (key == DN || key == S))
        {
            dir = Direction::Down;
        }
        else if ((dir != Direction::Left && dir != Direction::Right) && (key == LF || key == A))
        {
            dir = Direction::Left;
        }
        else if ((dir != Direction::Right && dir != Direction::Left) && (key == RT || key == _D))
        {
            dir = Direction::Right;
        }
        prevkey = key;
    }
}
void game_over()
{
    in_play = false;
    boom = true;
}
void new_game()
{
    in_play = true;
    if (wiggler != NULL)
    {
        wiggler->Destroy(&wiggler);
    }
    wiggler = NULL;
    wiggler->append(&wiggler, 1, 1);
    wiggler_head = wiggler;
    wiggler_tail = wiggler;

    WINDOW* win = Singleton::windows()->Get(winName.c_str());
    wclear(win);
    draw_field();
    //wrefresh(win);
    //redrawwin(win);

    dir = Direction::Right;
    growth_remaining = 4;
    food_nutrition = 4;
    moarFood = true;
}
void place_food(int X, int Y, int nutrition)
{
    if (food == nullptr)
    {
        food = (struct FoodParticle*)malloc(sizeof(struct FoodParticle));
    }
    food->X = X;
    food->Y = Y;
    food->nutrition = nutrition;
}
void moar_food()
{
    int x = 0;
    int y = 0;
    while(true)
    {
        x = (rand() % maxWidth) + 1;
        y = (rand() % (maxHeight -3)) + 1;

//        bool terminal_offset_check = true;
//
//        if (x < 0 || x > field_width)
//            terminal_offset_check = false;
//
//        if (y < 1 || y > field_height - 2)
//            terminal_offset_check = false;

        if (/*terminal_offset_check && */!wiggler->HitTest(&wiggler, x, y, true))
            break;
    }
    place_food(x, y, food_nutrition);
    moarFood = false;
    drawFood = true;
}
void newPosition(struct BodySegment** head_ref)
{
    struct BodySegment* head = *head_ref;
    head = head->next;
    wiggler = head;
    if (head->HitTest(&head, head->X, head->Y, false))
    {
        game_over();
    }
    else if (food != nullptr)
    {
        if (head->HitTest(&head, food->X, food->Y, true))
        {
            if (sound)
                cout << '\a';
            growth_remaining += food->nutrition;
            moarFood = true;
        }
    }
    if (moarFood)
    {
        moar_food();
    }
}
void one_move()
{
    struct BodySegment* head = wiggler->GetHead(&wiggler);
    struct BodySegment* tail = wiggler->GetTail(&wiggler);

    if (head == nullptr || tail == nullptr)
        return;

    int xMov = 0;
    int yMov = 0;

    if (dir == Direction::Right)
    {
        if (head->X + 2 == maxWidth)
        {
            //struck the right wall
            game_over();
            return;
        }
        else
        {
            xMov = 1;
        }
    }
    if (dir == Direction::Left)
    {
        if (head->X - 1 < 1)
        {
            //struck the left wall
            game_over();
            return;
        }
        else
        {
            xMov = -1;
        }
    }
    if (dir == Direction::Up)
    {
        if (head->Y - 1 == 0)
        {
            //struck the top wall
            game_over();
            return;
        }
        else
        {
            yMov = -1;
        }
    }
    if (dir == Direction::Down)
    {
        if (head->Y + 1 == maxHeight - 2)
        {
            //struck the bottom wall
            game_over();
            return;
        }
        else
        {
            yMov = 1;
        }
    }

    if (xMov != 0 || yMov != 0)
    {
        if (xMov != 0)
        {
            head->append(&head, head->X + xMov, head->Y);
        }
        else if (yMov != 0)
        {
            head->append(&head, head->X, head->Y + yMov);
        }
        newPosition(&head);
    }

    if (growth_remaining < 1)
    {
        wiggler = wiggler->DestroyTail(&tail);
    }
    else
    {
        growth_remaining--;
    }
}
void one_frame()
{
    struct BodySegment* head = wiggler->GetHead(&wiggler);
    struct BodySegment* tail = wiggler->GetTail(&wiggler);

    if (head == nullptr || tail == nullptr)
        return;

    if (wiggler_head != head)
    {
        //move head
        Singleton::windows()->PrintToCoordinates(winName.c_str(), head->X, head->Y, "%s", charHead.c_str());
        wiggler_head = head;
    }
    if (wiggler_tail != tail)
    {
        //move tail
        Singleton::windows()->PrintToCoordinates(winName.c_str(), tail->X, tail->Y, "%s", charClear.c_str());
        wiggler_tail = tail;
    }
    if (drawFood)
    {
        Singleton::windows()->PrintToCoordinates(winName.c_str(), food->X, food->Y, "%s", charFood.c_str());
        drawFood = false;
    }
}
void show_help()
{
    Singleton::windows()->PrintToCoordinates(winName.c_str(), 1, 1, "%s", "SNAKE!  Eat the food particles ( X ) to grow!");
    Singleton::windows()->PrintToCoordinates(winName.c_str(), 1, 2, "%s", "F5:       Enable/Disable sound");
    Singleton::windows()->PrintToCoordinates(winName.c_str(), 1, 3, "%s", "Spacebar: Start Game");
}
void kaboom()
{
    Singleton::windows()->PrintToCoordinates(winName.c_str(), 1, maxHeight / 2, "%s", "GAME OVER!   Press SPACEBAR for a new snake.");
    show_help();
    boom = false;
}

Wiggler::Wiggler(const char *_win)       // Constructor
{
    winName = std::string(_win);
};

void Wiggler::wiggle()
{
    WINDOW* win = Singleton::windows()->Get(winName.c_str());
    draw_field();
    show_help();
    wrefresh(win);
    redrawwin(win);
    //game loop
    while(true)
    {
        wrefresh(win);
        //input
        int maybeKey = -1;
        maybeKey = Singleton::windows()->GetLastInput(winName.c_str());
        if (maybeKey > -1 && prevkey != maybeKey){
            prevkey = key;
            key = maybeKey;
        }
        //process
        GameCommon::Sleep(speed);
//        GameCommon::Sleep(1);
//        moar_food();
//        GameCommon::PrintToCoordinates(winName.c_str(), food->X, food->Y, "%s", charFood.c_str());
//        continue;
        if (in_play)
        {
            set_direction();
            one_move();
            //output
            one_frame();
        }
        else if (boom)
        {
            kaboom();
        }
        else if (key == SB)
        {
            new_game();
            key = -1;
        }
        else if (key == F5)
        {
            sound = !sound;
            Singleton::windows()->PrintToCoordinates(winName.c_str(), 1, maxHeight - 1, "%s%i", "Sound: ", sound);
            key = -1;
        }
    }
}






















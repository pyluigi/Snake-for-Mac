#include "render.h"
#include "input.h"
#include <cstdint>
#include <cstdlib>

bool game_over = false;
// coordinates are a byte and the first 4 bits are the Y coordinates and the last 4 bits are the X coordinates
struct Snake
{
    uint8_t* sn;
    size_t r_size;
    size_t f_size;
};

struct Apple
{
    uint8_t pos;
};

Scr _Snake_To_Scr(const Snake &snake)
{
    Scr scr;
    scr = init();

    for (int i = 0;i < (snake.f_size + 1);i++)
    {
        scr.s[snake.sn[i] >> 4][(snake.sn[i] << 4) >> 4] = true;
    };
    return scr;
}

Snake _extend(const Snake &snake)
{
    Snake New;
    New.r_size = 2 * (snake.r_size + 1) - 1;
    New.f_size = snake.f_size;
    New.sn = new uint8_t[New.r_size + 1];
    for (int i = 0;i < (snake.r_size + 1);i++)
    {
        New.sn[i] = snake.sn[i];
    };
    for (int i = 0;i < (snake.r_size + 1);i++)
    {
        New.sn[i + snake.r_size] = 0;
    };
    return New;
}

void Extend(Snake &snake)
{
    snake.f_size += 1;
    if (snake.f_size > snake.r_size)
    {
        snake = _extend(snake);
    };
    if (snake.f_size > 1) {
    snake.sn[snake.f_size] = ((snake.sn[snake.f_size - 1] << 4) - (snake.sn[snake.f_size - 2] << 4)) + ((snake.sn[snake.f_size - 1] >> 4) - (snake.sn[snake.f_size - 2] >> 4));
    } else
    {
        snake.sn[snake.f_size] = snake.sn[snake.f_size - 1] + (1 << 4);
    };
}

uint8_t abs(short x)
{
    if (x < 0)
    {return -x;} else {return x;};
};

void Move(Snake &snake,Dir dir)
{
    if (snake.f_size != 0)
    {
    for (int i = 0;i < snake.f_size;i++)
    {
        snake.sn[i] = snake.sn[i + 1];
    };
    };
    snake.sn[snake.f_size] += dir.x;
    snake.sn[snake.f_size] += (abs(dir.y) << 4)*dir.y;
    if (snake.f_size != 0)
    {
    for (int i = 0;i < snake.f_size;i++)
    {
        if (snake.sn[i] == snake.sn[snake.f_size])
        {
            game_over = true; 
            break;
        };
    };
    };
}

Scr _Apple_To_Scr(const Apple &apple)
{
    Scr scr;
    scr = init();
    scr.s[apple.pos >> 4][(apple.pos << 4) >> 4] = true;
    return scr;
}

Apple Create_Apple()
{
    Apple apple;
    apple.pos = ((std::rand() % X) << 4) + (std::rand() % Y);
    return apple;
}


int main()
{
    setNonBlocking(true);
    std::srand(1);
    Scr screen;
    Snake snake;
    Apple apple;
    Dir dir;
    uint8_t Score = 0;

    screen = init();

    snake.r_size = 0;
    snake.f_size = 0;
    snake.sn = new uint8_t[1];
    snake.sn[0] = 1;
    apple = Create_Apple();
    std::cout << "#######3.#######" << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    std::cout << "#######2.#######" << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    std::cout << "#######1.#######" << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    std::cout << "#######GO#######" << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(250));
    while (!game_over)
    {
       Inp(dir); 
       Move(snake,dir);
       screen = add(_Snake_To_Scr(snake),_Apple_To_Scr(apple));
       render(screen); 
       // std::cout << (int)(apple.pos - snake.sn[snake.f_size]) << std::endl;
       if ((int)(snake.sn[snake.f_size] - apple.pos) % 128 == 0)
       {
            Extend(snake);
            apple = Create_Apple();
            Score++;
       };
    };
    std::cout << "###Game Over!###" << std::endl;
    std::cout << "Score: " << (int)Score << std::endl;
    return 0;
}
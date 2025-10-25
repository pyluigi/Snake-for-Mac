#include <iostream>

#define X 16
#define Y 16

struct Scr
{
    bool s[Y][X];
};

Scr init()
{
    Scr New;
    for (int i = 0;i < Y;i++)
    {
        for (int j = 0;j < X;j++)
        {
            New.s[i][j] = 0;
        };
    };
    return New;
};

Scr add(const Scr &scr1,const Scr &scr2)
{
    Scr New;
    for (int i = 0;i < Y;i++)
    {
        for (int j = 0;j < X;j++)
        {
            New.s[i][j] = scr1.s[i][j] | scr2.s[i][j];
        };
    };
    return New;
}

void render(const Scr &scr)
{
    for (int i = 0;i < Y;i++)
    {
        for (int j = 0;j < X;j++)
        {
            if (scr.s[i][j])
            {
                std::cout << "*";
            } else 
            {
                std::cout << " ";
            };
        };
        std::cout << "\n";
    };
}
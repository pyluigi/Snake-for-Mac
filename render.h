#ifndef RENDER_H
#define RENDER_H

#include <iostream>

#define X 16
#define Y 16

struct Scr
{
    bool s[Y][X];
};

Scr add(const Scr &scr1,const Scr &scr2);
Scr init();
void render(const Scr &scr);

#endif
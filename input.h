#ifndef INPUT_H
#define INPUT_H

#include <termios.h>
#include <unistd.h>
#include <sys/select.h>
#include <chrono>
#include <thread>

struct Dir
{
    short x;
    short y;
};

void setNonBlocking(bool enable);
bool kbhit();
Dir Inp(Dir &x);

#endif
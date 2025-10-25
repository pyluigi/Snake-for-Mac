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

void setNonBlocking(bool enable) {
    termios ttystate;
    tcgetattr(STDIN_FILENO, &ttystate);

    if (enable) {
        ttystate.c_lflag &= ~(ICANON | ECHO); // disable canonical mode & echo
    } else {
        ttystate.c_lflag |= (ICANON | ECHO);  // restore defaults
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &ttystate);
}

bool kbhit() {
    timeval tv = {0, 0};
    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(STDIN_FILENO, &fds);
    select(STDIN_FILENO + 1, &fds, nullptr, nullptr, &tv);
    return FD_ISSET(STDIN_FILENO, &fds);
}


Dir Inp(Dir &x)
{
    std::this_thread::sleep_for(std::chrono::milliseconds(250));
    if (kbhit()) {
    char c = getchar();
    if (c == 'w') {x.x = 0;
                   x.y = -1;}
    else if (c == 'a') {x.x = -1;
                   x.y = 0;}
    else if (c == 's') {x.x = 0;
                   x.y = 1;}
    else if (c == 'd') {x.x = 1;
                   x.y = 0;};
    };
    return x;
}


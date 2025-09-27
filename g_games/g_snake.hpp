#include "ASnake.hpp"

class g_snake : public ASnake
{
private:
    /* data */
public:
    g_snake(/* args */);
    ~g_snake();
};

g_snake::g_snake(/* args */)
{
}

g_snake::~g_snake()
{
}

void destructor() __attribute__((destructor));
void destructor()
{
    std::cout << "Closing GAME1 ?" << std::endl;
    return;
}

void creator() __attribute__((constructor));
void creator()
{
    std::cout << "Loading GAME1 ?" << std::endl;
    return;
}

extern "C" IGame *entryPoint()
{
    IGame *test = new g_snake();
    return test;
}
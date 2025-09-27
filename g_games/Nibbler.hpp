#include "ASnake.hpp"

class Nibbler : public ASnake
{
private:

public:
    Nibbler(/* args */);
    void start_game(Core *core) override;
    void gen_fruit(std::vector <std::string> *map, std::vector <Snake> *body, Core *core);
    std::vector<Snake> create_snake(std::vector <std::string> *map);
    ~Nibbler();
};

Nibbler::Nibbler(/* args */)
{
    this->_name = "nibbler";
}

Nibbler::~Nibbler()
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
    IGame *test = new Nibbler();
    return test;
}

#include "ASnake.hpp"

class Game_cent : public ASnake
{
    private:
    public:
        Game_cent() { _name = "centipede";}
        void start_game(Core *core);
        void print_snake(std::vector <std::string> *map, std::vector<std::vector<Snake>> *list_body);
        std::vector<Snake> create_snake(std::vector <std::string> *map, int x, int y, int size, int last);
        starships create_fly_obj(std::vector <std::string> *map, int x, int y, char skin, bool act);
        void move_starship(std::vector <std::string> *map, starships *A380, int key);
        std::vector<Snake> create_snake(std::vector <std::string> *map) override;
        int check_proj_buddy(Core *core, std::vector <std::string> *map, starships *proj, std::vector<std::vector<Snake>> *list_body);
        void centipede_move_head(std::vector <std::string> *map, std::vector<std::vector<Snake>> *list_body, Core *core);
        void stop_projectile(Core *core, std::vector <std::string> *map, starships *proj, std::vector<std::vector<Snake>> *list_body);
        void new_snake(std::vector <std::string> *map, std::vector<std::vector<Snake>> *list_body);
        const std::string &getName () const {return _name;};

};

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
    IGame *test = new Game_cent();
    return test;
}
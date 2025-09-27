/*
**   /$$$$$$   /$$$$$$                      /$$
**  /$$__  $$ /$$__  $$                    | $$
** | $$  \ $$| $$  \__/ /$$$$$$$   /$$$$$$ | $$   /$$  /$$$$$$
** | $$$$$$$$|  $$$$$$ | $$__  $$ |____  $$| $$  /$$/ /$$__  $$
** | $$__  $$ \____  $$| $$  \ $$  /$$$$$$$| $$$$$$/ | $$$$$$$$
** | $$  | $$ /$$  \ $$| $$  | $$ /$$__  $$| $$_  $$ | $$_____/
** | $$  | $$|  $$$$$$/| $$  | $$|  $$$$$$$| $$ \  $$|  $$$$$$$
** |__/  |__/ \______/ |__/  |__/ \_______/|__/  \__/ \_______/
*/

#include <ostream>
#include <iostream>
#include <vector>
#include <filesystem>
#include <fstream>
#include <unistd.h>
#include "../lib/IDisplayModule.hpp"
#include "../lib/IGame.hpp"
#include "../lib/Core.hpp"

class ASnake : public IGame
{
    private:
    public:
        std::string _name;
        ASnake() { _name = "snake";}
        virtual std::vector<Snake> create_snake(std::vector <std::string> *map);
        std::map<char, std::string> sprite_list();
        void rand_wall(std::vector <std::string> *map);
        void change_lib(int key, Core *core, std::map<char, std::string> sprites_map);
        bool change_game(int key, Core *core, std::map<char, std::string> sprites_map);
        void grow(std::vector <std::string> *map, std::vector<Snake> *body);
        void print_snake(std::vector <std::string> *map, std::vector <Snake> *body);
        void start_game(Core *core);
        std::vector <std::string> gen_map(std::string path);
        void gen_fruit(std::vector <std::string> *map, std::vector <Snake> *body, Core *core);
        void move_body(std::vector <std::string> *map, std::vector <Snake> *body);
        int is_fruit(std::vector <std::string> *map);
        const std::string &getName () const;
        void end_game(Core *core, std::map<char, std::string> sprites_map);
        virtual ~ASnake() {}
};

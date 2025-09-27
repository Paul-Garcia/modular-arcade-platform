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

#include "ASnake.hpp"

void ASnake::grow(std::vector <std::string> *map, std::vector<Snake> *body)
{
    Snake part;
    if ((*map)[(*body).back().x + 1][(*body).back().y] == ' ') {
        part.x = (*body).back().x + 1;
        part.y = (*body).back().y;
        part.ch = 'o';
        (*body).push_back(part);
    } else if ((*map)[(*body).back().x][(*body).back().y + 1] == ' ') {
        part.x = (*body).back().x;
        part.y = (*body).back().y + 1;
        part.ch = 'o';
        (*body).push_back(part);
    } else if ((*map)[(*body).back().x][(*body).back().y - 1] == ' ') {
        part.x = (*body).back().x;
        part.y = (*body).back().y - 1;
        part.ch = 'o';
        (*body).push_back(part);
    } else {
        part.x = (*body).back().x - 1;
        part.y = (*body).back().y;
        part.ch = 'o';
        (*body).push_back(part);
    }
}

void ASnake::print_snake(std::vector <std::string> *map, std::vector <Snake> *body)
{
    for (const auto& snake : *body) {
        (*map)[snake.x][snake.y] = snake.ch;
    }
}

int ASnake::is_fruit(std::vector <std::string> *map)
{
    for(int m = 0; m < (*map).size(); m++) {
        for(int p = 0; (*map)[m][p] != '\0'; p++) {
            if ((*map)[m][p] == 'x') {
                return 1;
            }
        }
    }
    return 0;
}

void ASnake::gen_fruit(std::vector <std::string> *map, std::vector <Snake> *body, Core *core)
{
    int x = rand() % 24, y = rand() % 32;

    if (is_fruit(map) == 0) {
        core->score = core->score + 1;
        grow(map, body);
        core->lib_gra->upframerate();
        while ((*map)[x][y] != ' ') {
            x = rand() % 24;
            y = rand() % 32;
        }
        (*map)[x][y] = 'x';
    }
}

std::vector <std::string> ASnake::gen_map(std::string path)
{
    std::vector <std::string> map;
    std::string tmp;

    std::ifstream file(path);
    while (std::getline (file, tmp)) {
        map.push_back(tmp);
    }
    return map;
}

void ASnake::move_body(std::vector <std::string> *map, std::vector <Snake> *body)
{
    for (int i = (*body).size()-1; i >= 1; i--) {
        (*map)[(*body)[i].x][(*body)[i].y] = ' ';
        (*body)[i].x = (*body)[i-1].x;
        (*body)[i].y = (*body)[i-1].y;
        (*map)[(*body)[i].x][(*body)[i].y] = 'y';
    }
}

void ASnake::change_lib(int key, Core *core, std::map<char, std::string> sprites_map)
{
    if (key == 9)
    {
        (*core).index_gras = ((*core).index_gras >= (*core).libs_gras.size() - 1) ? 0 : (*core).index_gras += 1;
        core->lib_gra->istop();
        DLLoader<IDisplayModule> load;
        core->lib_gra = load.getInstance((*core).libs_gras.at((*core).index_gras).c_str(), "entryPoint", core->_handle_idisp);
        core->lib_gra->iinit();
        core->lib_gra->iinit_sprite(sprites_map);
    }
    if (key == 8)
    {
        (*core).index_gras = ((*core).index_gras == 0) ? (*core).libs_gras.size() - 1 : (*core).index_gras -= 1;
        core->lib_gra->istop();
        DLLoader<IDisplayModule> load;
        core->lib_gra = load.getInstance((*core).libs_gras.at((*core).index_gras).c_str(), "entryPoint", core->_handle_idisp);
        core->lib_gra->iinit();
        core->lib_gra->iinit_sprite(sprites_map);
    }
}

bool ASnake::change_game(int key, Core *core, std::map<char, std::string> sprites_map)
{

    if (key == 6)
    {
        (*core).index_games = ((*core).index_games >= (*core).libs_games.size() - 1) ? 0 : (*core).index_games += 1;
        core->lib_gra->istop();
        DLLoader<IGame> load;
        (*core).lib_gam = load.getInstance((*core).libs_games.at((*core).index_games).c_str(), "entryPoint", core->_handle_game);
        (*core).lib_gam->start_game(core);
        core->score = 0;
        return true;
    }
    if (key == 7)
    {
        (*core).index_games = ((*core).index_games == 0) ? (*core).libs_games.size() - 1 : (*core).index_games -= 1;
        core->lib_gra->istop();
        DLLoader<IGame> load;
        (*core).lib_gam = load.getInstance((*core).libs_games.at((*core).index_games).c_str(), "entryPoint", core->_handle_game);
        (*core).lib_gam->start_game(core);
        core->score = 0;
        return true;
    }
    return false;
}

std::map<char, std::string> ASnake::sprite_list()
{
    std::map<char, std::string> sprites_map;
    sprites_map[' '] = "./sprites/floor1.png";
    sprites_map['x'] = "./sprites/fruit.png";
    sprites_map['*'] = "./sprites/wall.png";
    sprites_map['o'] = "./sprites/corps1.png";
    sprites_map['y'] = "./sprites/tete1.png";
    sprites_map['v'] = "r";
    return sprites_map;
}

void ASnake::rand_wall(std::vector <std::string> *map)
{
    for(int x = 0; x < ((*map).size()*80/100); x++) {
        for(int y = 0; y < (*map)[x].size(); y++) {
            if(x == 1) {
                if((rand() % 100) < 10) (*map)[x][y] = '5';
                continue;
            }
            if(x != 0  && y != 0 && y != 1 && y != (*map)[x].size()-2 && (*map)[x - 1][y - 1] != '5' && (*map)[x - 1][y + 1] != '5')
                if((rand() % 100) < 10) (*map)[x][y] = '5';
        }
    }
}

std::vector<Snake> ASnake::create_snake(std::vector <std::string> *map)
{
    std::vector<Snake> body;
    Snake head;
    head.x = 16;
    head.y = 22;
    head.ch = 'y';
    body.push_back(head);
    grow(map, &body);
    grow(map, &body);
    return body;
}

void ASnake::end_game(Core *core, std::map<char, std::string> sprites_map)
{
    DLLoader<IGame> load;
    int x = 10, key = 0;
    std::cout << "|" << core->lib_gam->getName() << "|" << std::endl;
    std::ofstream fichier("score.txt", std::ios::app);
    fichier << core->lib_gam->getName() << " " << core->score << " " << core->playerName << std::endl;
    fichier.close();
    core->score = 0;
    while (1) {
        core->lib_gra->iclear();
        core->lib_gra->iprint("GAME OVER", 2, 60, 90);
        core->lib_gra->iprint("Restart", 10, 90, 30);
        core->lib_gra->iprint("Menu", 14, 90, 30);
        core->lib_gra->iprint("Exit", 18, 90, 30);
        core->lib_gra->iprint(">", x, 80, 30);
        key = core->lib_gra->igetch();
        if (key == 1) x -= 4;
        if (key == 2) x += 4;
        if (x < 10) x = 18;
        if (x > 18) x = 10;
        change_lib(key, core, sprites_map);
        if (key == 5) {
            switch (x)
            {
            case 10:
                core->lib_gra->istop();
                return;
            case 14:
                core->lib_gra->istop();
                core->lib_gam = load.getInstance("./g_games/Menu.so", "entryPoint", core->_handle_game);
                return;
            case 18:
                core->lib_gra->istop();
                exit(0);
                break;
            default:
                break;
            }
        }
        core->lib_gra->irefresh();
    }
}

void ASnake::start_game(Core *core)
{
    std::map<char, std::string> sprites_map = sprite_list();
    std::vector <std::string> map = gen_map("./g_games/map.txt");
    std::vector<Snake> body = create_snake(&map);
    int key = -1, last = 1, x1 = 0, y1 = 0;
    (*core).lib_gra->iinit();
    (*core).lib_gra->iinit_sprite(sprites_map);
    std::cout << body.size() << std::endl;
    core->score = -1;
    int test = 0;

    while(1) {
        (*core).lib_gra->irefresh();
        (*core).lib_gra->iclear();
        print_snake(&map, &body);
        gen_fruit(&map, &body, core);
        (*core).lib_gra->print_map(map, sprites_map);
        core->lib_gra->iprint(core->playerName, 7, 130, 40);
        core->lib_gra->iprint("Your score: " + std::to_string(core->score), 9, 130, 40);
        key = core->lib_gra->igetch();
        change_lib(key, core, sprites_map);
        if(change_game(key, core, sprites_map) == true) return;
        if (key == 10)
        {
            core->lib_gra->istop();
            sprites_map = sprite_list();
            map = gen_map("./g_games/map.txt");
            body = create_snake(&map);
            core->score = 0;
            int key = -1, last = 1, x1, y1;
            return;
        }
        if (key == 5)
        {
            (*core).lib_gra->istop();
            DLLoader<IGame> load;
            (*core).lib_gam = load.getInstance("./g_games/Menu.so", "entryPoint", core->_handle_game);
            return;
        }
        key = (last == 1 && key == 2) ? -1 : key;
        key = (last == 2 && key == 1) ? -1 : key;
        key = (last == 3 && key == 4) ? -1 : key;
        key = (last == 4 && key == 3) ? -1 : key;
        last = (key >= 1 && key <= 4) ? key : last;
        x1 = (last == 3) ? -1 : (last == 4) ? 1 : 0;
        y1 = (last == 1) ? -1 : (last == 2) ? 1 : 0;
        if(test > 2) {
            if((map)[body[0].x + y1][body[0].y + x1] == 'o') {
                move_body(&map, &body);
                (*core).lib_gra->move(&map, &body[0].x, &body[0].y, last);
                print_snake(&map, &body);
                (*core).lib_gra->print_map(map, sprites_map);
                (*core).lib_gra->irefresh();
                break;
            }
            if((map)[body[0].x + y1][body[0].y + x1] == '*') {
                move_body(&map, &body);
                (*core).lib_gra->move(&map, &body[0].x, &body[0].y, last);
                print_snake(&map, &body);
                (*core).lib_gra->print_map(map, sprites_map);
                (*core).lib_gra->irefresh();
                if (x1 == 1) body[0].y = 1;
                else if (x1 == -1) body[0].y = map[0].size() - 2;
                else if (y1 == 1) body[0].x = 1;
                else if (y1 == -1) body[0].x = map.size() - 2;
            } else {
                move_body(&map, &body);
                (*core).lib_gra->move(&map, &body[0].x, &body[0].y, last);
            }
            test = 0;
        }
        test += 1;
    }
    end_game(core, sprites_map);
}

const std::string &ASnake::getName () const
{
    return _name;
}

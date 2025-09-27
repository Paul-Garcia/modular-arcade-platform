#include "Nibbler.hpp"

void Nibbler::gen_fruit(std::vector <std::string> *map, std::vector <Snake> *body, Core *core)
{
    std::cout <<  (*map).size() << (*map)[0].size() << std::endl;
    int x = rand() % (*map).size(), y = rand() % (*map)[0].size(), i = 0;

    while (i != 20) {
        while ((*map)[x][y] != ' ') {
            x = rand() % (*map).size();
            y = rand() % (*map)[0].size();
        }
        (*map)[x][y] = 'x';
        i += 1;
    }
}

std::vector<Snake> Nibbler::create_snake(std::vector <std::string> *map)
{
    std::vector<Snake> body;
    Snake head;
    head.x = 1;
    head.y = 4;
    head.ch = 'y';
    body.push_back(head);
    grow(map, &body);
    grow(map, &body);
    grow(map, &body);
    return body;
}

std::vector<std::string> read_directory() {
    std::vector<std::string> all_maps;

    for (const auto & entry : std::filesystem::directory_iterator("./g_games/nibbler_maps/")) {
        if (std::filesystem::is_regular_file(entry)) {
            std::cout << entry.path().string() << std::endl;
            all_maps.push_back(entry.path().string());
        }
    }

    return all_maps;
}

void Nibbler::start_game(Core *core)
{
    std::map<char, std::string> sprites_map = sprite_list();
    std::vector <std::string> all_maps = read_directory();
    std::vector <std::string> map = gen_map(all_maps[(rand() % all_maps.size())]);
    std::vector<Snake> body = create_snake(&map);
    int key = -1, last = 1, x1 = 0, y1 = 0;
    int last_move = last;
    (*core).lib_gra->iinit();
    (*core).lib_gra->iinit_sprite(sprites_map);
    std::cout << body.size() << std::endl;
    gen_fruit(&map, &body, core);
    int test = 0, win = 0;

    while(1) {
        (*core).lib_gra->irefresh();
        (*core).lib_gra->iclear();
        print_snake(&map, &body);
        //gen_fruit(&map, &body, core);
        (*core).lib_gra->print_map(map, sprites_map);
        core->lib_gra->iprint(core->playerName, 7, 130, 40);
        core->lib_gra->iprint("Your score: " + std::to_string(core->score), 9, 130, 40);
        key = core->lib_gra->igetch();
        if (is_fruit(&map) == 0) {
            key = 10;
            win = 1;
        }
        change_lib(key, core, sprites_map);
        if(change_game(key, core, sprites_map) == true) return;
        if (key == 10)
        {

            sprites_map = sprite_list();
            map = gen_map(all_maps[(rand() % all_maps.size())]);
            body = create_snake(&map);
            if (win == 0) core->score = 0;
            int key = -1, last = 1, x1, y1;
            core->lib_gra->istop();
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
        std::cout << "last:" << last << "|" << std::endl;
        if(test > 2) {
            if((map)[body[0].x + y1][body[0].y + x1] == 'o') break;
            if((map)[body[0].x + y1][body[0].y + x1] == ' ' || (map)[body[0].x + y1][body[0].y + x1] == 'x') {
                if ((map)[body[0].x + y1][body[0].y + x1] == 'x') {
                    grow(&map, &body);
                    core->score += 10;
                }
                move_body(&map, &body);
                (*core).lib_gra->move(&map, &body[0].x, &body[0].y, last);
            } else {
                last = (rand() % 4) + 1;
                x1 = (last == 3) ? -1 : (last == 4) ? 1 : 0;
                y1 = (last == 1) ? -1 : (last == 2) ? 1 : 0;
                while ((map)[body[0].x + y1][body[0].y + x1] == '*' || (map)[body[0].x + y1][body[0].y + x1] == 'o') {
                    last = (rand() % 4) + 1;
                    x1 = (last == 3) ? -1 : (last == 4) ? 1 : 0;
                    y1 = (last == 1) ? -1 : (last == 2) ? 1 : 0;
                }
            }
            test = 0;
        }
        test += 1;
    }
    end_game(core, sprites_map);
}
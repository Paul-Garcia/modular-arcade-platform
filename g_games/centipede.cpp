/*
** EPITECH PROJECT, 2022
** B-OOP-400-MAR-4-1-arcade-lucas.giorsetti
** File description:
** teslib1.c
*/

#include "centipede.hpp"
#include <time.h>

std::vector<Snake> Game_cent::create_snake(std::vector <std::string> *map)
{
    std::vector<Snake> body;
    Snake head;
    head.x = 1;
    head.y = 1;
    head.ch = 'y';
    body.push_back(head);
    grow(map, &body);
    grow(map, &body);
    return body;
}

void Game_cent::move_starship(std::vector <std::string> *map, starships *A380, int key)
{
    if (key == 3 && (*map)[(*A380).x][(*A380).y - 1] != '*')
    {
        (*map)[(*A380).x][(*A380).y] = ' ';
        (*A380).y -= 1;
        (*map)[(*A380).x][(*A380).y] = 'v';
        return;
    }
    if (key == 4 && (*map)[(*A380).x][(*A380).y + 1] != '*')
    {
        (*map)[(*A380).x][(*A380).y] = ' ';
        (*A380).y += 1;
        (*map)[(*A380).x][(*A380).y] = 'v';
        return;
    }
}

starships Game_cent::create_fly_obj(std::vector <std::string> *map, int x, int y, char skin, bool act)
{
    starships A380;
    A380.active = act;
    A380.x = x;//24
    A380.y = y;//20
    A380.ch = skin;//v
    if(act == true)
        (*map)[A380.x][A380.y] = A380.ch;
    return A380;
}

void update_projectile(std::vector <std::string> *map, starships *proj)
{
        if(proj->active == true) {
            if((*map)[proj->x][proj->y] == 'v') {
                (*map)[proj->x][proj->y] = 'v';
                proj->x -= 1;
                return;
            }
            if(proj->x != 0 && proj->y != 0) {
                (*map)[proj->x][proj->y] = ' ';
                proj->x -= 1;
            }
            (*map)[proj->x][proj->y] = proj->ch;
            if(proj->x == 0) {
                (*map)[proj->x][proj->y] = '*';
                proj->active = false;
            }
        }
}

std::vector<Snake> Game_cent::create_snake(std::vector <std::string> *map, int x, int y, int size, int last)
{
    std::vector<Snake> body;
    Snake head;
    head.x = x;
    head.y = y;
    head.ch = 'y';
    head.size = size;
    head.last = last;
    body.push_back(head);
    for (size_t i = 0; i < size - 1; i++) {
        grow(map, &body);
    }
    return body;
}

int Game_cent::check_proj_buddy(Core *core, std::vector <std::string> *map, starships *proj, std::vector<std::vector<Snake>> *list_body)
{
    int x = 0, y = 0, posx = 0, posy = 0;
    if((*map)[proj->x - 1][proj->y] == 'o') {
        std::cout << "ma que luigi !" << std::endl;
        for (const auto& body : *list_body) {
            y = 0;
            x++;
            for (const auto& snake : body) {
                y++;
                if (snake.x == proj->x - 1 && snake.y == proj->y) {
                    if((*map)[proj->x][proj->y] != 'v')
                        (*map)[proj->x][proj->y] = ' ';
                    int max = 0;
                    for (const auto& snake2 : body) {
                        (*map)[snake2.x][snake2.y] = ' ';
                        max ++;
                    }
                    std::cout << y << " " << max << std::endl;
                    posx = body[0].x;
                    posy = body[0].y;
                    (*list_body).erase((*list_body).begin() + (x - 1));
                    if (y == max) {
                        list_body->push_back(create_snake(map, posx, posy, max - 1, 3)); //marche pas je ne sais pas pourqoi
                    } else {
                        list_body->push_back(create_snake(map, proj->x - 1, proj->y - 1, y-1, 3));
                        list_body->push_back(create_snake(map, proj->x - 1, proj->y + 1, max - y, 4));
                    }
                    (*map)[proj->x - 1][proj->y] = '5';
                    proj->active = false;
                    return 1;
                }
            }
        }
    } else if((*map)[proj->x - 1][proj->y] == 'y')
    {
        x = 0;
        core->score += 10;
        for (const auto& body : *list_body) {
            x++;
            for (const auto& snake : body) {
                if (snake.x == proj->x - 1 && snake.y == proj->y) {
                    for (const auto& snake2 : body) {
                        (*map)[snake2.x][snake2.y] = ' ';
                    }
                    (*list_body).erase((*list_body).begin() + (x - 1));
                    if((*map)[proj->x][proj->y] != 'v')
                        (*map)[proj->x][proj->y] = ' ';
                    proj->active = false;
                    return 1;
                }
            }
        }
    }
    return 0;
}

void Game_cent::stop_projectile(Core *core, std::vector <std::string> *map, starships *proj, std::vector<std::vector<Snake>> *list_body)
{
    if(proj->active == true) {
        if((*map)[proj->x - 1][proj->y] != ' ') {
            if(proj->x - 1 != 0 && check_proj_buddy(core, map, proj, list_body) == 0) {
                (*map)[proj->x - 1][proj->y] = (*map)[proj->x - 1][proj->y] - 1;
                if((*map)[proj->x - 1][proj->y] == '0')
                    (*map)[proj->x - 1][proj->y] = ' ';
                (*map)[proj->x][proj->y] = ' ';
                proj->active = false;
            }
        }
    }
}

void Game_cent::centipede_move_head(std::vector <std::string> *map, std::vector<std::vector<Snake>> *list_body, Core *core)
{
    int move;
    for (auto& body : *list_body) {
        move = (body[0].last == 3) ? -1 : 1;
        if ((*map)[(body)[0].x][(body)[0].y + move] == ' ' || (*map)[(body)[0].x][(body)[0].y + move] == 't') {
            move_body(map, &body);
            (*core).lib_gra->move(map, &(body)[0].x, &(body)[0].y, body[0].last);
        } else {
            move_body(map, &body);
            if((*map)[body[0].x + 1][body[0].y] == ' ') {
                move_body(map, &body);
                (*core).lib_gra->move(map, &body[0].x, &body[0].y, 2);
            }
            body[0].last = (body[0].last == 4) ? 3 : 4;
        }
    }
}

void Game_cent::print_snake(std::vector <std::string> *map, std::vector<std::vector<Snake>> *list_body)
{
    for (const auto& body : *list_body) {
        for (const auto& snake : body) {
            (*map)[snake.x][snake.y] = snake.ch;
        }
    }
}

void Game_cent::new_snake(std::vector <std::string> *map, std::vector<std::vector<Snake>> *list_body)
{
    if(list_body->size() == 0 || (rand() % 1000) == 0) {
        std::vector<Snake> body = create_snake(map, 1, (rand() % 30) + 1, (rand() % 12) + 1, 3);
        list_body->push_back(body);
    }
}


void Game_cent::start_game(Core *core)
{
    srand(time(NULL));
    std::map<char, std::string> sprites_map;
    sprites_map[' '] = "./sprites/floor1.png";
    sprites_map['x'] = "./sprites/fruit.png";
    sprites_map['*'] = "./sprites/wall.png";
    sprites_map['5'] = "./sprites/wall.png";
    sprites_map['4'] = "./sprites/wall4.png";
    sprites_map['3'] = "./sprites/wall3.png";
    sprites_map['2'] = "./sprites/wall2.png";
    sprites_map['1'] = "./sprites/wall1.png";
    sprites_map['o'] = "./sprites/corps1.png";
    sprites_map['y'] = "./sprites/tete1.png";
    sprites_map['t'] = "./sprites/Wave.png";
    sprites_map['v'] = "./sprites/ship.png";


    std::vector <std::string> map = gen_map("./g_games/map.txt");
    std::vector<Snake> body = create_snake(&map, 1, 1, 5, 4);
    std::vector<std::vector<Snake>> list_body;
    list_body.push_back(body);
    starships A380 = create_fly_obj(&map, 23, 20, 'v', true);
    starships projectile = create_fly_obj(&map, 0, 0, 't', false);
    int key = -1, last = 4, x1, y1;
    rand_wall(&map);
    (*core).lib_gra->iinit();
    (*core).lib_gra->iinit_sprite(sprites_map);

    int test = 0;

    while(1) {
        (*core).lib_gra->irefresh();
        (*core).lib_gra->iclear();
        print_snake(&map, &list_body);
        (*core).lib_gra->print_map(map, sprites_map);
        stop_projectile(core, &map, &projectile, &list_body);
        key = (*core).lib_gra->igetch();
        change_lib(key, core, sprites_map);
        if(change_game(key, core, sprites_map) == true) return;
        if (key == 10)
        {
            core->lib_gra->istop();
            sprites_map = sprite_list();
            map = gen_map("./g_games/map.txt");
            body = create_snake(&map);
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
        update_projectile(&map, &projectile);
        if (key == 11 && projectile.active == false)
        {
            std::cout << "JE RENTRE DANS LA CONDITION DE TIR" <<std::endl;
            projectile.x = A380.x;
            projectile.y = A380.y;
            map[projectile.x][projectile.y] = A380.ch;
            projectile.active = true;
        }
        move_starship(&map, &A380, key);
        if(test > 2) {
            centipede_move_head(&map, &list_body, core);
            test = 0;
        }
        test += 1;
        for (const auto& body : list_body)
        {
            if(map[body[0].x][body[0].y + 1] == 'v' || map[body[0].x][body[0].y - 1] == 'v') {
                std::cout << "on va dedans tu sais !\n" << std::endl;
                test = -1;
            }
        }
        if(test == -1) break;
        new_snake(&map, &list_body);
    }
    end_game(core, sprites_map);
}
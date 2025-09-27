/*
** EPITECH PROJECT, 2022
** B-OOP-400-MAR-4-1-arcade-lucas.giorsetti
** File description:
** teslib1.c
*/

#include "ncurses.hpp"
#include <fstream>

Display_sf::Display_sf() {
    _name = "ncurses";
}
void Display_sf::iinit() {
    initscr();
    start_color();
    _framerate = 100;
    // std::cout << "init 1 ?" << std::endl;
};
void Display_sf::istop() {
    endwin();
};
void Display_sf::iprint(std::string str, int x, int y, int size) {
    mvprintw(x, y, str.c_str());
}
void Display_sf::print_map(std::vector <std::string> map, std::map<char, std::string> sprites_map) {
    init_pair(1, COLOR_RED, COLOR_BLACK);
    init_pair(2, COLOR_GREEN, COLOR_BLACK);
    init_pair(3, COLOR_YELLOW, COLOR_BLACK);
    init_pair(4, COLOR_BLACK, COLOR_YELLOW);
    init_pair(5, COLOR_BLACK, COLOR_WHITE);
    init_pair(6, COLOR_BLUE, COLOR_BLACK);
    for(int row = 0; row < map.size(); row++) {
        for(int col = 0; col < map[row].length(); col++) {
            if(map[row][col] == 'y') {
                attron(COLOR_PAIR(1));
            } else if(map[row][col] == ' ') {
                attron(COLOR_PAIR(2));
            } else if(map[row][col] == 'o') {
                attron(COLOR_PAIR(3));
            } else if(map[row][col] == 'x') {
                attron(COLOR_PAIR(4));
            } else if(map[row][col] == '*') {
                attron(COLOR_PAIR(5));
            } else if(map[row][col] == 'v' || map[row][col] == 't') {
                attron(COLOR_PAIR(6));
            }
            printw("%c", map[row][col]);
            if(map[row][col] == 'y') {
                attroff(COLOR_PAIR(1));
            } else if(map[row][col] == ' ') {
                attroff(COLOR_PAIR(2));
            } else if(map[row][col] == 'o') {
                attroff(COLOR_PAIR(3));
            } else if(map[row][col] == 'x') {
                attroff(COLOR_PAIR(4));
            } else if(map[row][col] == '*') {
                attroff(COLOR_PAIR(5));
            } else if(map[row][col] == 'v' || map[row][col] == 't') {
                attroff(COLOR_PAIR(6));
            }
        }
        printw("\n");
    }
};
void Display_sf::move(std::vector <std::string> *map, int *x, int *y, int key) {
    if (key == -1)
        return;
    int x1 = (key == 3) ? -1 : (key == 4) ? 1 : 0;
    int y1 = (key == 1) ? -1 : (key == 2) ? 1 : 0;
    if((*map)[*x + y1][*y + x1] != ' ' && (*map)[*x + y1][*y + x1] != 'x')
        return;
    (*map)[*x][*y] = ' ';
    (*map)[*x + y1][*y + x1] = 'y';
    *x += y1;
    *y += x1;
};
void Display_sf::irefresh() {
    refresh();
};
void Display_sf::iclear() {
    clear();
};
void Display_sf::iinit_sprite(std::map<char, std::string> sprites_map)
{

}
void Display_sf::upframerate() {
    _framerate -= 1;
};
int Display_sf::igetch() {
    timeout(_framerate);
    int x = getch();
    std::cout << x << std::endl;
    switch (x) {
        case 122: return 1; //z
        case 115: return 2; //s
        case 113: return 3; //q
        case 100: return 4; //d
        case 10: return 5; //enter
        case 65: return 6; //haut
        case 66: return 7; //bas
        case 68: return 8; //gauche
        case 67: return 9; //droite
        case 114: return 10; //r
        case 32: return 11; //espace
        default: return -1;
    }
};
const std::string &Display_sf::getName () const
{
    return _name;
}

void Display_sf::printUsrName(Core *core)
{
    std::string temp;
    char ch;

    while ((ch = getch()) != '\n')
    {
        if (ch == -1)
            continue;
        if (ch == 59) {
            temp.pop_back();
            continue;
        }
        temp.push_back(ch);
        ch = getch();
    }
    core->playerName = temp;
    clear();
    return;
}

void destructor() __attribute__((destructor));
void destructor()
{
    std::cout << "Closing ncurses ?" << std::endl;
    return;
}

void creator() __attribute__((constructor));
void creator()
{
    std::cout << "Loading ncurses library ?" << std::endl;
    return;
}

extern "C" IDisplayModule *entryPoint()
{
    IDisplayModule *test = new Display_sf();
    return test;
}

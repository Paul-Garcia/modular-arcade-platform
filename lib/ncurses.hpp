/*
** EPITECH PROJECT, 2022
** B-OOP-400-MAR-4-1-arcade-lucas.giorsetti
** File description:
** teslib1.c
*/

#include "IDisplayModule.hpp"
#include <ostream>
#include <iostream>
#include <curses.h>
#include <vector>
#include <map>
#include "./Core.hpp"

void *__dso_handle = nullptr;

class Display_sf : virtual public IDisplayModule
{
    private:
        std::string _name;
        int _framerate = 100;
    public:
        Display_sf();
        void iinit();
        void istop();
        void upframerate();
        void iprint(std::string str, int x, int y, int size);
        void iinit_sprite(std::map<char, std::string> sprites_map);
        void print_map(std::vector <std::string> map, std::map<char, std::string> sprites_map);
        void move(std::vector <std::string> *map, int *x, int *y, int key);
        void irefresh();
        void iclear();
        int igetch();
        const std::string &getName () const;
        void printUsrName(Core *core);
};
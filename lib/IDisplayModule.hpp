/*
** EPITECH PROJECT, 2022
** B-OOP-400-MAR-4-1-arcade-lucas.giorsetti
** File description:
** IDisplayModule.hpp
*/

#pragma once
#include <vector>
#include <iostream>
#include <ostream>
#include <map>
#include "./Core.hpp"

class Core;

class IDisplayModule {
    public :
    virtual ~ IDisplayModule () = default ;
    virtual void iinit () = 0;
    virtual void istop () = 0;
    virtual void upframerate() = 0;
    virtual void iprint(std::string str, int x, int y, int size) = 0;
    virtual void print_map(std::vector <std::string> map, std::map<char, std::string> sprites_map) = 0;
    virtual void move(std::vector <std::string> *map, int *x, int *y, int key) = 0;
    virtual void iinit_sprite(std::map<char, std::string> sprites_map) = 0;
    virtual void irefresh() = 0;
    virtual void iclear() = 0;
    virtual int igetch() = 0;
    virtual const std::string &getName () const = 0;
    virtual void printUsrName(Core *core) = 0;
};
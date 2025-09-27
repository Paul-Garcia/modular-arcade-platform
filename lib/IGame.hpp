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
#include "IDisplayModule.hpp"
#include "../lib/Core.hpp"

class Core;

struct Snake {
    int x;
    int y;
    char ch;
    int last;
    int size;
};

struct starships {/*were meant to fly
                    Hands up and touch the sky
                    Can't stop 'cause we're so high
                    Let's do this one more time, oh*/
    int x;
    int y;
    char ch;
    bool active;
};

class IGame {
    public :
    virtual ~ IGame () = default ;
    virtual const std::string &getName () const = 0;
    virtual void start_game(Core *core) = 0;
};

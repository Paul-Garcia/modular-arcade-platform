/*
** EPITECH PROJECT, 2022
** tek2
** File description:
** Menu.hpp
*/

#pragma once
#include <ostream>
#include <iostream>
#include <vector>
#include <filesystem>
#include <fstream>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include "../lib/IDisplayModule.hpp"
#include "../lib/IGame.hpp"
#include "../lib/Core.hpp"

class Menu2 : virtual public IGame
{
private:
    std::vector <std::string> path;
    std::string _name;
public:
    Menu2() {
        this->_name = "Menu";
    }
    const std::string &getName () const {return _name;};
    virtual void start_game(Core *core) {print_menu(core);};
    void g_listing(Core *core, int i, int j, std::vector <std::string> files, std::vector <std::string> files_lib);
    void files(int *max, std::vector <std::string> *_files, std::string path);
    int print_menu(Core *core);
    std::vector <std::string> get_path() { return path;}
    ~Menu2() {}
};

/*
** EPITECH PROJECT, 2022
** B-OOP-400-MAR-4-1-arcade-lucas.giorsetti
** File description:
** Core.hpp
*/
#pragma once
#include "IDisplayModule.hpp"
#include "IGame.hpp"
#include "DLLoader.hpp"

class IGame;
class IDisplayModule;

class Core {
    public:
        std::vector <std::string> path;
        int index_gras = 0;
        int index_games = 0;
        std::vector<std::string> libs_gras;
        std::vector<std::string> libs_games;

        IDisplayModule *lib_gra;
        void *_handle_idisp;
        IGame *lib_gam;
        void *_handle_game;
        int score = 0;
        std::string playerName = "";
        void load_libs(std::string path_gra, std::string path_gam)
        {
            DLLoader<IDisplayModule> load;
            this->lib_gra = load.getInstance(path_gra.c_str(), "entryPoint", _handle_idisp);
            DLLoader<IGame> load2;
            this->lib_gam = load2.getInstance(path_gam.c_str(), "entryPoint", _handle_game);
        }
};

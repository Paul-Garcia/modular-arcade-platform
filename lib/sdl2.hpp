/*
** EPITECH PROJECT, 2022
** B-OOP-400-MAR-4-1-arcade-lucas.giorsetti
** File description:
** teslib1.c
*/

#include <ostream>
#include <iostream>
#include "SDL2/SDL.h"
#include <SDL2/SDL_ttf.h>
#include <vector>
#include "./Core.hpp"
#include "IDisplayModule.hpp"

void *__dso_handle = nullptr;

class Display_sdl : virtual public IDisplayModule
{
    private:
        std::string _name;
        SDL_Window* _window;
        SDL_Renderer* _renderer;
        TTF_Font* _font;
        SDL_Surface* _imageSurface;
        SDL_Texture* _texture;
        std::map<char, SDL_Texture*> _sprites_map;
        int _framerate = 30;
    public:
        Display_sdl();
        ~Display_sdl();
        void iinit();
        void istop();
        void upframerate();
        void print_map(std::vector<std::string> map, std::map<char, std::string> sprites_map);
        void iprint(std::string str, int x, int y, int size);
        void move(std::vector<std::string> *map, int *x, int *y, int key);
        void iinit_sprite(std::map<char, std::string> sprites_map);
        void irefresh();
        void iclear();
        int igetch();
        void printUsrName(Core *core);
        const std::string &getName () const;
};

void destructor() __attribute__((destructor));
void destructor()
{
    std::cout << "Closing sfml ?" << std::endl;
    return;
}

void creator() __attribute__((constructor));
void creator()
{
    std::cout << "Loading sfml library ?" << std::endl;
    return;
}

extern "C" IDisplayModule *entryPoint()
{
    IDisplayModule *test = new Display_sdl();
    return test;
}

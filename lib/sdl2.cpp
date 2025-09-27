/*
** EPITECH PROJECT, 2022
** B-OOP-400-MAR-4-1-arcade-lucas.giorsetti
** File description:
** teslib1.c
*/

#include "sdl2.hpp"
#include <map>
#include <vector>
#include <SDL2/SDL_image.h>

Display_sdl::Display_sdl() {
    _name = "sdl2";
}
Display_sdl::~Display_sdl() {
    SDL_DestroyRenderer(_renderer);
    SDL_DestroyWindow(_window);
    SDL_Quit();
}

void Display_sdl::iinit()
{
    SDL_Init(SDL_INIT_VIDEO);
    _window = SDL_CreateWindow("SDL2 window", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, 1600, 1200, 0);
    _renderer = SDL_CreateRenderer(_window, -1, SDL_RENDERER_ACCELERATED);
    std::cout << "????\n" << std::endl;
    TTF_Init();
    _font = TTF_OpenFont("./lib/4B30.TTF", 40);
    std::cout << "????\n" << std::endl;
    SDL_Surface *imageSurface = IMG_Load("./floor1.png");
    _texture = SDL_CreateTextureFromSurface(_renderer, imageSurface);
    _framerate = 30;
}

void Display_sdl::istop()
{
    SDL_DestroyRenderer(_renderer);
    SDL_DestroyWindow(_window);
    SDL_Quit();
}

void Display_sdl::iprint(std::string str, int x, int y, int size) {
    str = (str == "") ? " " : str;
    SDL_Color color = {255, 255, 255};
    SDL_Surface* surface = TTF_RenderText_Solid(_font, str.c_str(), color);
    SDL_Texture* texture = SDL_CreateTextureFromSurface(_renderer, surface);
    SDL_Rect rect = {y*10, x*40, surface->w, surface->h};
    SDL_RenderCopy(_renderer, texture, NULL, &rect);
    SDL_FreeSurface(surface);
    SDL_DestroyTexture(texture);
}

void Display_sdl::print_map(std::vector<std::string> map, std::map<char, std::string> sprites_map)
{
    for(int m = 0; m < map.size(); m++) {
        for(int p = 0; map[m][p] != '\0'; p++) {
            SDL_Rect spriteRect = {p * 40, m * 40, 40, 40};
            SDL_RenderCopy(_renderer, _sprites_map[' '], NULL, &spriteRect);
            if(sprites_map[map[m][p]] == "r")
            {
                SDL_Rect rect = {p*40, m*40, 40, 40};
                SDL_SetRenderDrawColor(_renderer, 255, 0, 0, SDL_ALPHA_OPAQUE);
                SDL_RenderFillRect(_renderer, &rect);
                continue;
            }
            SDL_RenderCopy(_renderer, _sprites_map[map[m][p]], NULL, &spriteRect);
        }
    }
}

void Display_sdl::move(std::vector<std::string> *map, int *x, int *y, int key) {
    if(key == -1)
        return;
    int x1 = (key == 3) ? -1 : (key == 4) ? 1 : 0;
    int y1 = (key == 1) ? -1 : (key == 2) ? 1 : 0;
    if((*map)[*x + y1][*y + x1] != ' ' && (*map)[*x + y1][*y + x1] != 'x')
        return;
    (*map)[*x][*y] = ' ';
    (*map)[*x + y1][*y + x1] = 'y';
    *x += y1;
    *y += x1;
}
void Display_sdl::irefresh() {
    SDL_SetRenderDrawColor(_renderer, 0, 0, 0, 0);
    SDL_RenderPresent(_renderer);
    SDL_Delay(1000/_framerate);

};
void Display_sdl::upframerate() {
    _framerate += 1;
}
void Display_sdl::iclear(){
    SDL_SetRenderDrawColor(_renderer, 0, 0, 0, 0);
    SDL_RenderClear(_renderer);

}
void Display_sdl::iinit_sprite (std::map<char, std::string> sprites_map)
{
    for (const auto& [name, iComp] : sprites_map) {
        SDL_Surface *imageSurface = IMG_Load(sprites_map[name].c_str());
        _sprites_map[name] = SDL_CreateTextureFromSurface(_renderer, imageSurface);
    }
}
int Display_sdl::igetch(){
    SDL_Event event;
    while (SDL_PollEvent(&event))
    {
        switch (event.type)
        {
            case SDL_QUIT:
                exit(1);
                break;
            case SDL_KEYDOWN:
                SDL_Keycode keyCode = event.key.keysym.sym;
                std::cout << keyCode << std::endl;
                while (SDL_PollEvent(&event)){};
                switch (keyCode) {
                    case 122: return 1; //z
                    case 115: return 2; //s
                    case 113: return 3; //q
                    case 100: return 4; //d
                    case 13: return 5; //enter
                    case 1073741906: return 6; //haut
                    case 1073741905: return 7; //bas
                    case 1073741904: return 8; //gauche
                    case 1073741903: return 9; //droite
                    case 114: return 10; //r
                    case 32: return 11; //espace
                    default: return -1;
                }
        }
    }
    return -1;
}
const std::string &Display_sdl::getName () const {
    return _name;
}

void Display_sdl::printUsrName(Core *core)
{
    SDL_StartTextInput();
    std::string temp;
    bool quit = false;
    while (!quit) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_QUIT:
                    quit = true;
                    break;
                case SDL_KEYDOWN:
                    if (event.key.keysym.sym == SDLK_RETURN) {
                        core->playerName = temp;
                        return;
                    }
                    break;
                case SDL_TEXTINPUT:
                    temp = temp + event.text.text;
                    std::cout << event.text.text << std::endl;
                    break;
            }
            iprint(temp, 5, 65, 40);
            irefresh();
        }
    }

    SDL_StopTextInput();
}

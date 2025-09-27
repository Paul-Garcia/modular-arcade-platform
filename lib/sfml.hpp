/*
** EPITECH PROJECT, 2022
** B-OOP-400-MAR-4-1-arcade-lucas.giorsetti
** File description:
** teslib1.c
*/

#include <ostream>
#include <iostream>
#include <SFML/Graphics.hpp>
#include <vector>
#include "IDisplayModule.hpp"
#include <stdlib.h>
#include "./Core.hpp"

void *__dso_handle = nullptr;

class Display_sf : virtual public IDisplayModule
{
    private:
        std::string _name;
        sf::RenderWindow _window;
        sf::Font _font;
        int _framerate = 30;
        std::map<char, sf::Texture> _sprites_map;
    public:
        Display_sf();
        void iinit();
        void istop();
        void upframerate();
        void iprint(std::string str, int x, int y, int size);
        virtual void print_map(std::vector <std::string> map, std::map<char, std::string> sprites_map);
        void move(std::vector <std::string> *map, int *x, int *y, int key);
        void iinit_sprite(std::map<char, std::string> sprites_map);
        void irefresh();
        void iclear();
        int igetch();
        void printUsrName(Core *core);
        const std::string &getName () const;
};



// if(sprites_map[map[m][p]] == "r")
// {
//     sf::RectangleShape square(sf::Vector2f(40, 40));
//     square.setFillColor(sf::Color::Blue);
//     square.setPosition(p *40, m * 40);
//     test.push_back(square);
//     continue;
// }
// if(sprites_map[map[m][p]] == "m")
// {
//     sf::RectangleShape square(sf::Vector2f(40, 40));
//     square.setFillColor(sf::Color::White);
//     square.setPosition(p *40, m * 40);
//     test.push_back(square);
//     continue;
// }
// if(map[m][p] == 'x') {
//     sf::Texture *texture = new(sf::Texture);
//     texture->loadFromFile(sprites_map[' ']);
//     sf::Sprite sprite;
//     sprite.setTexture(*texture);
//     sprite.setPosition(p *40, m * 40);
//     spr.push_back(sprite);
//     sf::Texture *texture2 = new(sf::Texture);
//     texture2->loadFromFile(sprites_map['x']);
//     sf::Sprite sprite2;
//     sprite2.setTexture(*texture2);
//     sprite2.setPosition(p *40, m * 40);
//     spr.push_back(sprite2);
// } else {
//     sf::Texture *texture = new(sf::Texture);
//     texture->loadFromFile(sprites_map[map[m][p]]);
//     sf::Sprite sprite;
//     sprite.setTexture(*texture);
//     sprite.setPosition(p *40, m * 40);
//     spr.push_back(sprite);
// }
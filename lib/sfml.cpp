/*
** EPITECH PROJECT, 2022
** B-OOP-400-MAR-4-1-arcade-lucas.giorsetti
** File description:
** teslib1.c
*/

#include "sfml.hpp"

Display_sf::Display_sf() {
    _name = "sfml";
    _font.loadFromFile("./lib/4B30.TTF");
}
void Display_sf::iinit() {
    _framerate = 30;
    _window.create(sf::VideoMode(1600, 1200), "SFML window");
    _window.setFramerateLimit(_framerate);
};
void Display_sf::upframerate() {
    _framerate += 1;
    _window.setFramerateLimit(_framerate);
};
void Display_sf::istop() {
    _window.close();
};
void Display_sf::iprint(std::string str, int x, int y, int size) {
    sf::Text text(str, _font , size);
    text.setFillColor(sf::Color::White);
    text.setPosition(y*10, x*40);
    _window.draw(text);
};
void Display_sf::print_map(std::vector <std::string> map, std::map<char, std::string> sprites_map)
{
     sf::Texture tex;
    for(int m = 0; m < map.size(); m++) {
        for(int p = 0; map[m][p] != '\0'; p++) {
            sf::Sprite spri;
            spri.setTexture(_sprites_map[' ']);
            spri.setPosition(p *40, m * 40);
            _window.draw(spri);
            if(sprites_map[map[m][p]] == "r") {
                sf::RectangleShape square(sf::Vector2f(40, 40));
                square.setFillColor(sf::Color::Red);
                square.setPosition(p *40, m * 40);
                _window.draw(square);
                continue;
            }
            spri.setTexture(_sprites_map[map[m][p]]);
            spri.setPosition(p *40, m * 40);
            _window.draw(spri);
        }
    }
}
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
}
void Display_sf::irefresh() {
    _window.display();
};
void Display_sf::iclear() {
    _window.clear(sf::Color::Black);
};
void Display_sf::iinit_sprite(std::map<char, std::string> sprites_map) {
    for (const auto& [name, iComp] : sprites_map) {
        sf::Texture tex;
        tex.loadFromFile(sprites_map[name]);
        _sprites_map[name] = tex;
    }
}
int Display_sf::igetch() {
    sf::Event event;
    while (_window.pollEvent(event))
        if (event.type == sf::Event::KeyPressed)
        {
            int x = event.key.code;
            std::cout << x << std::endl;
            while (_window.pollEvent(event)){};
            switch (x) {
                case 25: return 1; //z
                case 18: return 2; //s
                case 16: return 3; //q
                case 3: return 4; //d
                case 58: return 5; //enter
                case 73: return 6; //haut
                case 74: return 7; //bas
                case 71: return 8; //gauche
                case 72: return 9; //droite
                case 17: return 10; //r
                case 57: return 11; //espace
                default: return -1;
            }
            return -1;
        }
    return -1;
};
const std::string &Display_sf::getName () const
{
    return _name;
}

void Display_sf::printUsrName(Core *core)
{
    std::string temp;
    sf::Font font = _font;
    sf::Text text("", font, 40);
    text.setPosition(sf::Vector2f(650, 200));

    while (_window.isOpen())
    {
        sf::Event event;
        while (_window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                _window.close();
            else if (event.type == sf::Event::TextEntered)
            {
                if (event.text.unicode == 8 && !temp.empty())
                    temp.pop_back();
                else if (event.text.unicode == 13)
                {
                    core->playerName = temp;
                    _window.close();
                    return;
                }
                else if (event.text.unicode < 128)
                    temp.push_back(static_cast<char>(event.text.unicode));
            }
        }
        text.setString(temp);
        _window.draw(text);
        _window.display();
    }
}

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
    IDisplayModule *test = new Display_sf();
    return test;
}

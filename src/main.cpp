/*
** EPITECH PROJECT, 2023
** abbb rcade
** File description:
** main
*/

#include <ostream>
#include <iostream>
#include <dlfcn.h>
#include <iostream>
#include <filesystem>
#include <vector>
#include "../lib/Core.hpp"

int main(int ac, char **av)
{
    Core core;
    for (const auto & entry : std::filesystem::directory_iterator(".")) {
        if (std::filesystem::is_regular_file(entry)) {
            if (entry.path().extension() == ".so") {
                core.libs_gras.push_back(entry.path().string());
                std::cout << entry.path().string() << std::endl;
            }
        }
    }
    std::cout << "------------------t" << std::endl;
    for (const auto & entry : std::filesystem::directory_iterator("./g_games")) {
        if (std::filesystem::is_regular_file(entry)) {
            if (entry.path().extension() == ".so" && entry.path().filename().string() != "Menu.so") {
                core.libs_games.push_back(entry.path().string());
                std::cout << entry.path().filename().string() << std::endl;
            }
        }
    }
    core.load_libs(av[1], "./g_games/Menu.so");
    std::cout << core.lib_gam->getName() << std::endl;
    core.lib_gam->start_game(&core);
    while(1) {
        core.lib_gam->start_game(&core);
    }
}

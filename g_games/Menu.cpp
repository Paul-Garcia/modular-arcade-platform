/*
** EPITECH PROJECT, 2022
** tek2
** File description:
** Menu.cpp
*/

#include "Menu.hpp"

// void *__dso_handle = nullptr;

std::string get_score(std::string game)
{
    std::ifstream fichier("score.txt");
    std::string ligne, meilleure_ligne;
    int meilleur_score = 0;
    if (fichier.is_open()) {
        while (std::getline(fichier, ligne)) {
            if (ligne.find(game) != std::string::npos) {
                std::string mot = ligne.substr(0, ligne.find(' '));
                std::string score_str = ligne.substr(ligne.find(' ') + 1);
                int score = std::stoi(score_str);
                std::cout << "le score maa zaz e:" << score << std::endl;
                if (score > meilleur_score) {
                    meilleur_score = score;
                    meilleure_ligne = ligne;
                }
            }
        }
    }
    fichier.close();
    if (meilleure_ligne.empty())
        return game + " " + '0' + "";
    return meilleure_ligne;
}

void Menu2::g_listing(Core *core, int i, int j, std::vector <std::string> files, std::vector <std::string> files_lib)
{
    char *token, *last_token, *result;
    token = strtok((char*)files[i].c_str(), "/");
    while (token != NULL) {
        last_token = token;
        token = strtok(NULL, "/");
    }
    token = strtok(last_token, ".");
    result = token;
    std::string game_name = result;
    token = strtok((char*)files_lib[j].c_str(), "/");
    while (token != NULL) {
        last_token = token;
        token = strtok(NULL, "/");
    }
    token = strtok(last_token, ".");
    result = token;
    std::string lib_name = result;
    core->lib_gra->iprint("Choose your game :", 1, 2, 40);
    core->lib_gra->iprint(game_name, 1, 65, 40);
    core->lib_gra->iprint("Choose your graphics library :", 3, 2, 40);
    core->lib_gra->iprint(lib_name, 3, 100, 40);
    core->lib_gra->iprint("Highest score: " + get_score("snake"), 10, 2, 40);
    core->lib_gra->iprint("Highest score: " + get_score("centipede"), 11, 2, 40);
    core->lib_gra->iprint("Highest score: " + get_score("nibbler"), 12, 2, 40);
    core->lib_gra->iprint("Select your name: ", 5, 2, 40);
    core->lib_gra->irefresh();

}

void Menu2::files(int *max, std::vector <std::string> *_files, std::string path)
{
    for (const auto & entry : std::filesystem::directory_iterator(path)) {
        if (std::filesystem::is_regular_file(entry)) {
            if (entry.path().extension() == ".so") {
                *max += 1;
                (*_files).push_back(entry.path());
            }
        }
    }
}

void change_lib(Core *core, int c)
{
    if (c == 9) {
        core->index_gras = (core->index_gras >= core->libs_gras.size() - 1) ? 0 : core->index_gras += 1;
        core->lib_gra->istop();
        DLLoader<IDisplayModule> load;
        core->lib_gra = load.getInstance(core->libs_gras.at(core->index_gras).c_str(), "entryPoint", core->_handle_idisp);
        core->lib_gra->iinit();
    } if(c == 8) {
        core->index_gras = (core->index_gras == 0) ?  core->libs_gras.size() - 1 : core->index_gras -= 1;
        core->lib_gra->istop();
        DLLoader<IDisplayModule> load;
        core->lib_gra = load.getInstance(core->libs_gras.at(core->index_gras).c_str(), "entryPoint", core->_handle_idisp);
        core->lib_gra->iinit();
    }
}

int Menu2::print_menu(Core *core)
{
    int c, i = 0, j = 0, max_lib = 0;
    int selected = 0; int max_games = 0;
    bool selecting = true;
    std::ifstream file;
    std::vector <std::string> g_files;
    std::vector <std::string> l_files;

    core->playerName = "";
    files(&max_games, &g_files, "./g_games/");
    files(&max_lib, &l_files, "./");
    core->lib_gra->iinit();
    core->lib_gra->iclear();
    g_listing(core, i, j, g_files, l_files);
    while (c != 5) {
        c = core->lib_gra->igetch();
        core->lib_gra->iclear();
        if (c == 1) {
            i += 1;
            if (i == max_games) i = 0;
        } else if (c == 2) {
            i -= 1;
            if (i < 0) i = max_games - 1;
        } else {
            change_lib(core, c);
        }
        g_listing(core, i, j, g_files, l_files);
    }
    core->lib_gra->iclear();
    g_listing(core, i, j, g_files, l_files);
    c = 0;
    while (c != 5) {
        c = core->lib_gra->igetch();
        core->lib_gra->iclear();
        if (c == 1) {
            j += 1;
            if (j == max_lib) j = 0;
        } else if (c == 2) {
            j -= 1;
            if (j < 0) j = max_lib - 1;
        } else {
            change_lib(core, c);
        }
        g_listing(core, i, j, g_files, l_files);
    }
    core->lib_gra->printUsrName(core);
    std::cout << "|j:" << j << "|i:"<< i << "|" << std::endl;
    core->index_games = i;
    core->index_gras = j;
    core->path.push_back(g_files[i]);
    core->path.push_back(l_files[j]);
    core->lib_gra->istop();
    core->load_libs(l_files[j], g_files[i]);
    return 1;
}

void destructor() __attribute__((destructor));
void destructor()
{
    std::cout << "Closing MENU ?" << std::endl;
    return;
}

void creator() __attribute__((constructor));
void creator()
{
    std::cout << "Loading MENU ?" << std::endl;
    return;
}

extern "C" IGame *entryPoint()
{
    IGame *test = new Menu2();
    return test;
}
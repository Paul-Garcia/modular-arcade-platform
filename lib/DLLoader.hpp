/*
** EPITECH PROJECT, 2022
** B-OOP-400-MAR-4-1-arcade-lucas.giorsetti
** File description:
** DLLoader.hpp
*/

#include <dlfcn.h>

template <typename T>
class DLLoader {
    public :
        void *_handle;
        DLLoader(){};
        ~ DLLoader(){};
        T *getInstance(const char *path_lib, const char *entry_name, void *handle) {
            std::cout << path_lib << std::endl;
            handle = dlopen(path_lib, RTLD_LAZY);
            if (!handle) {
                std::cout << "handle marche pas" << std::endl;
                exit(84);
            }
            typedef T *(*Ep)(void);
            Ep entryPoint = (Ep) dlsym(handle, entry_name);
            return entryPoint();
        }
};
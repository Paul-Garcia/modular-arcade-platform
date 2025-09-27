##  _____ ______    ________   ___  __     _______    ________  ___   ___        _______      
## |\   _ \  _   \ |\   __  \ |\  \|\  \  |\  ___ \  |\  _____\|\  \ |\  \      |\  ___ \     
## \ \  \\\__\ \  \\ \  \|\  \\ \  \/  /|_\ \   __/| \ \  \__/ \ \  \\ \  \     \ \   __/|    
##  \ \  \\|__| \  \\ \   __  \\ \   ___  \\ \  \_|/__\ \   __\ \ \  \\ \  \     \ \  \_|/__  
##   \ \  \    \ \  \\ \  \ \  \\ \  \\ \  \\ \  \_|\ \\ \  \_|  \ \  \\ \  \____ \ \  \_|\ \ 
##    \ \__\    \ \__\\ \__\ \__\\ \__\\ \__\\ \_______\\ \__\    \ \__\\ \_______\\ \_______\ 
##     \|__|     \|__| \|__|\|__| \|__| \|__| \|_______| \|__|     \|__| \|_______| \|_______|



SRC		=		src

NAME	=		arcade

INCLUDE_PATH = -std=c++20 -g3
HOMEBREW = /opt/homebrew/Cellar/

SFML_FLAGS = -lsfml-graphics -lsfml-window -lsfml-system
SDL2_FLAGS = -lSDL2 -lSDL2_ttf -lSDL2_image

ifeq ($(shell uname -s),Linux)
    # Linux
    INCLUDE_PATH += -fno-gnu-unique
endif
ifeq ($(shell uname -s),Darwin)
    # Mac OS X
    SFML_FLAGS += -I$(HOMEBREW)sfml/2.5.1_2/include -L$(HOMEBREW)sfml/2.5.1_2/lib
    SDL2_FLAGS += -I$(HOMEBREW)sdl2/2.26.4/include/SDL2
    SDL2_FLAGS += -I$(HOMEBREW)sdl2/2.26.4/include -L$(HOMEBREW)sdl2/2.26.4/lib
    SDL2_FLAGS += -I$(HOMEBREW)sdl2_image/2.6.3/include -L$(HOMEBREW)sdl2_image/2.6.3/lib
    SDL2_FLAGS += -I$(HOMEBREW)sdl2_ttf/2.20.2/include -L$(HOMEBREW)sdl2_ttf/2.20.2/lib -lSDL2_ttf
endif

all: $(NAME)

$(NAME):
	rm -f ./lib/*.o && rm -f ./g_games/*.o
	g++ -o ${NAME} ./src/*.cpp $(INCLUDE_PATH)

graphicals:
	cd ./lib && g++ -c -o ./sdl2.o ./sdl2.cpp -lSDL2 -lSDL2_ttf -fPIC && ld -shared -o ../arcade_sdl2.so ./sdl2.o -lSDL2 -lSDL2_ttf -lSDL2_image -fPIC
	cd ./lib && g++ -c -o ./ncurses.o ./ncurses.cpp -lncurses -fPIC && ld -shared -o ../arcade_ncurses.so ./ncurses.o -lncurses -fPIC
	cd ./lib && g++ -c -o ./sfml.o ./sfml.cpp $(SFML_FLAGS) -fPIC && ld -shared  -o ../arcade_sfml.so ./sfml.o $(SFML_FLAGS)

games:
	g++ $(INCLUDE_PATH) -c -fpic ./g_games/ASnake.cpp -o ASnake.o
	g++ $(INCLUDE_PATH) -c -fpic ./g_games/centipede.cpp -o centipede.o -I./g_games/
	g++ $(INCLUDE_PATH) -shared -o ./g_games/arcade_centipede.so centipede.o ASnake.o
	g++ $(INCLUDE_PATH) -c -fpic ./g_games/g_snake.cpp -o g_snake.o -I./g_games/
	g++ $(INCLUDE_PATH) -shared -o ./g_games/arcade_snake.so g_snake.o ASnake.o
	g++ $(INCLUDE_PATH) -c -fpic ./g_games/Nibbler.cpp -o Nibbler.o -I./g_games/
	g++ $(INCLUDE_PATH) -shared -o ./g_games/arcade_nibbler.so Nibbler.o ASnake.o
	cd ./g_games && g++ $(INCLUDE_PATH) -c -o ./Menu.o ./Menu.cpp -fPIC && g++ -shared -o ./Menu.so ./Menu.o -fPIC

core:
	rm -f ./lib/*.o && rm -f ./g_games/*.o
	g++ -o ${NAME} ./src/*.cpp $(INCLUDE_PATH)

clean:
	rm -f $(NAME)
	rm -f *.o *.so
	rm -f ./lib/*.o
	rm -f ./lib/*.so
	rm -f ./g_games/*.o
	rm -f ./g_games/*.so

fclean: clean

re: fclean all games graphicals
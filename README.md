# 🎮 Arcade Gaming Platform

A comprehensive modular arcade gaming platform built in C++ with dynamic library support, featuring multiple games, graphics libraries, and a sophisticated plugin architecture for extensible game development.

## ✨ Features

- **Modular Architecture**: Dynamic library system for games and graphics
- **Multiple Graphics Libraries**: SDL2, SFML, and NCurses support
- **Game Collection**: Snake, Nibbler, Centipede, and more
- **Plugin System**: Easy addition of new games and graphics libraries
- **Score Management**: Persistent high score tracking
- **Cross-Platform**: Works on multiple operating systems
- **Real-Time Rendering**: Smooth 60fps gameplay experience

## 🚀 Quick Start

### Prerequisites
- C++ compiler with C++17 support
- SDL2, SFML, and NCurses libraries
- Make build system

### Installation
```bash
git clone <your-repo-url>
cd B-OOP-400-MAR-4-1-arcade-lucas.giorsetti
make
```

### Usage
```bash
# Run with SDL2 graphics
./arcade ./arcade_sdl2.so

# Run with SFML graphics
./arcade ./arcade_sfml.so

# Run with NCurses (terminal)
./arcade ./arcade_ncurses.so
```

## 🎯 Available Games

### Classic Arcade Games
- **🐍 Snake**: Classic snake game with growing mechanics
- **🐛 Nibbler**: Advanced snake variant with multiple levels
- **🕷️ Centipede**: Shoot-em-up with segmented enemies
- **🎮 Menu System**: Game selection and navigation

### Game Features
- **High Scores**: Persistent score tracking across sessions
- **Multiple Levels**: Progressive difficulty and challenges
- **Smooth Controls**: Responsive input handling
- **Visual Effects**: Particle systems and animations

## 🏗️ Architecture

### Core Components
- **Core Engine**: Main game loop and state management
- **IGame Interface**: Abstract base class for all games
- **IGraphics Interface**: Abstract base class for graphics libraries
- **Plugin Loader**: Dynamic library management system

### Design Patterns
```cpp
class IGame {
public:
    virtual ~IGame() = default;
    virtual const std::string &getName() const = 0;
    virtual void start_game(Core *core) = 0;
};

class IGraphics {
public:
    virtual ~IGraphics() = default;
    virtual void display() = 0;
    virtual void handleInput() = 0;
};
```

## 🎨 Graphics Libraries

### Supported Libraries
| Library | Type | Features |
|---------|------|----------|
| **SDL2** | Modern 2D | Hardware acceleration, smooth rendering |
| **SFML** | Multimedia | Cross-platform, easy integration |
| **NCurses** | Terminal | ASCII art, keyboard navigation |

### Graphics Features
- **Sprite Rendering**: Efficient image and texture management
- **Animation System**: Frame-based sprite animations
- **Color Support**: Full RGB color palette
- **Input Handling**: Keyboard and mouse input processing

## 🎮 Game Development

### Adding New Games
1. **Create Game Class**: Inherit from `ASnake` base class
2. **Implement Interface**: Override required virtual methods
3. **Add to Build**: Update Makefile with new game
4. **Compile**: Build as shared library (.so file)

### Game Template
```cpp
#include "ASnake.hpp"

class MyGame : public ASnake {
public:
    MyGame() { _name = "MyGame"; }
    
    void start_game(Core *core) override {
        // Game initialization
    }
    
    const std::string &getName() const override {
        return _name;
    }
};
```

### Build Configuration
```makefile
# Add to Makefile
g++ $(INCLUDE_PATH) -c -fpic ./g_games/MyGame.cpp -o MyGame.o -I./g_games/
g++ $(INCLUDE_PATH) -shared -o ./g_games/MyGame.so MyGame.o ASnake.o
```

## 📊 Technical Specifications

### Performance
- **Frame Rate**: 60 FPS target
- **Memory Usage**: Optimized for minimal footprint
- **Loading Time**: Fast dynamic library loading
- **Responsiveness**: < 16ms input latency

### Supported Platforms
- **Linux**: Primary development platform
- **macOS**: Compatible with minor modifications
- **Windows**: Requires additional setup

## 🛠️ Build System

### Compilation
```bash
make          # Build all components
make clean    # Clean build artifacts
make re       # Clean and rebuild
```

### Build Output
- **Core Executable**: Main arcade platform
- **Graphics Libraries**: SDL2, SFML, NCurses plugins
- **Game Libraries**: Snake, Nibbler, Centipede games
- **Shared Objects**: Dynamic libraries (.so files)

## 🎯 Plugin Architecture

### Dynamic Loading
- **Runtime Loading**: Games and graphics loaded at startup
- **Hot Swapping**: Change graphics library without restart
- **Error Handling**: Graceful failure for missing libraries
- **Memory Management**: Proper cleanup and resource management

### Extension Points
- **New Games**: Easy addition of custom games
- **Graphics Libraries**: Support for additional rendering backends
- **Input Systems**: Configurable input handling
- **Audio Systems**: Extensible sound and music support

## 📈 Score System

### High Score Features
- **Persistent Storage**: Scores saved between sessions
- **Multiple Games**: Separate scoring for each game
- **Leaderboards**: Top scores display
- **Achievements**: Unlock system for milestones

### Score File Format
```
Snake: 1500
Nibbler: 3200
Centipede: 2800
```

## 🔧 Development Tools

### Debugging
- **Logging System**: Comprehensive debug output
- **Error Handling**: Graceful error recovery
- **Performance Profiling**: Built-in timing measurements
- **Memory Tracking**: Leak detection and monitoring

### Testing
- **Unit Tests**: Individual component testing
- **Integration Tests**: Full system testing
- **Performance Tests**: Frame rate and memory benchmarks
- **Compatibility Tests**: Cross-platform validation

---

**Built with ❤️ using C++ and modern game development techniques**
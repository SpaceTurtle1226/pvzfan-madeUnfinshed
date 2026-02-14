#include "Game.hpp"
#include <cstdlib>
#include <ctime>

int main() {
    srand(static_cast<unsigned>(time(nullptr)));
    
    Game game;
    if (!game.init()) {
        return 1;
    }
    
    game.run();
    game.shutdown();
    
    return 0;
}

// Plik: main.cpp
#include <SFML/Graphics.hpp>
#include "Game.h"

int main() {
    // ZMIANA: Powrót do wymiarów 1200x675
    Game game(1200, 675);
    game.run();
    return 0;
}
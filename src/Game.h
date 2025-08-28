#pragma once
#include <memory>
#include <vector>
#include <SFML/Graphics.hpp>
#include "Background.h"
#include "GameState.h"
#include "GameStats.h"

class Game {
public:
    Game();

    void run();

    void pushState(std::unique_ptr<GameState> state);
    void popState();
    void changeState(std::unique_ptr<GameState> state);
    GameState* peekState();
    GameState* getPreviousState();

    sf::RenderWindow& getWindow() { return window; }
    GameStats& getStats() { return stats; }
    Background& getBackground() { return background; }

private:
    sf::RenderWindow window;
    std::vector<std::unique_ptr<GameState>> states; // stos
    GameStats stats;
    Background background;
};


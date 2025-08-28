#pragma once
#include <SFML/System/Time.hpp>

class Game;

class GameState{
public:
    virtual ~GameState() = default;

    virtual void handleInput(Game &game) = 0;
    virtual void update(Game &game, sf::Time deltaTime) = 0;
    virtual void render(Game &game) = 0;
};
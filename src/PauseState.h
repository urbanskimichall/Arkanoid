#ifndef PAUSESTATE_H
#define PAUSESTATE_H

#include "GameState.h"
#include "ResourceManager.h"
#include <SFML/Graphics.hpp>

class PauseState : public GameState {
public:
    PauseState();

    void handleInput(Game& game) override;
    void update(Game& game, sf::Time deltaTime) override;
    void render(Game& game) override;

private:
    sf::RectangleShape overlay;
    sf::Text text;
};

#endif // PAUSESTATE_H




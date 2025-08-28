#ifndef MENUSTATE_H
#define MENUSTATE_H

#include "GameState.h"
#include "ResourceManager.h"

class MenuState : public GameState {
public:
    void handleInput(Game& game) override;
    void update(Game& game, sf::Time deltaTime) override;
    void render(Game& game) override;
};

#endif //MENUSTATE_H

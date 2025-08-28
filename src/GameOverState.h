#ifndef GAMEOVERSTATE_H
#define GAMEOVERSTATE_H

#include "GameState.h"

class GameOverState : public GameState {
public:

    void handleInput(Game& game) override;
    void update(Game& game, sf::Time deltaTime) override;
    void render(Game& game) override;
};


#endif //GAMEOVERSTATE_H

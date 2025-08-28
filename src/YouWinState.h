#ifndef YOUWINSTATE_H
#define YOUWINSTATE_H

#include "GameState.h"

class YouWinState : public GameState {
public:

    void handleInput(Game& game) override;
    void update(Game& game, sf::Time deltaTime) override;
    void render(Game& game) override;
};

#endif // YOUWINSTATE_H


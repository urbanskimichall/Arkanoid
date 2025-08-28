#ifndef HUD_H
#define HUD_H

#include <SFML/Graphics.hpp>
#include "GameStats.h"

class HUD {
public:
    HUD();

    void update(const GameStats& stats);
    void draw(sf::RenderTarget& target) const;

private:
    sf::Text scoreText;
    sf::Text levelText;
};

#endif // HUD_H

#ifndef BONUS_H
#define BONUS_H

#include <SFML/Graphics.hpp>
#include <memory>
#include "BonusEffect.h"

class Bonus {
    sf::RectangleShape shape;
    std::unique_ptr<BonusEffect> effect;
    float speed = 150.f;

public:
    Bonus(float x, float y, std::unique_ptr<BonusEffect> eff, sf::Color color);

    void update(sf::Time dt);
    void draw(sf::RenderTarget& target) const;
    sf::FloatRect getBounds() const;

    std::unique_ptr<BonusEffect> takeEffect();
};

#endif

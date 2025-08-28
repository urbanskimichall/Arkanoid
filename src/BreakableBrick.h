
#ifndef BREAKABLEBRICK_H
#define BREAKABLEBRICK_H

#include <SFML/Graphics/RectangleShape.hpp>
#include "Brick.h"

class BreakableBrick : public Brick {
public:
    BreakableBrick(float x, float y, float width, float height);

    void draw(sf::RenderTarget& target) const override;
    sf::FloatRect getBounds() const override;
    bool isDestroyed() const override { return destroyed; }
    void onHit() override { destroyed = true; }
    bool isBreakable() const override { return true; }

private:
    sf::RectangleShape shape;
    bool destroyed = false;
};

#endif //BREAKABLEBRICK_H

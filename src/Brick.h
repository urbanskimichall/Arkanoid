#ifndef BRICK_H
#define BRICK_H

#include <SFML/Graphics.hpp>

class Brick {
public:
    virtual ~Brick() = default;

    virtual void draw(sf::RenderTarget& target) const = 0;
    virtual sf::FloatRect getBounds() const = 0;

    virtual bool isDestroyed() const = 0;
    virtual void onHit() = 0;
    virtual bool isBreakable() const = 0;
};
#endif //BRICK_H
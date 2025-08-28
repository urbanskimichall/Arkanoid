#ifndef UNBREAKABLEBRICK_H
#define UNBREAKABLEBRICK_H
#include "Brick.h"
#include <SFML/Graphics/Rect.hpp>


class UnbreakableBrick : public Brick {
public:
    UnbreakableBrick(float x, float y, float width, float height);

    void draw(sf::RenderTarget& target) const override;
    sf::FloatRect getBounds() const override;
    bool isDestroyed() const override { return false; }
    void onHit() override { /* nic się nie dzieje */ }
    bool isBreakable() const override { return false; }

private:
    sf::RectangleShape shape;
};

#endif //UNBREAKABLEBRICK_H

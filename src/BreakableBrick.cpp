#include "BreakableBrick.h"

BreakableBrick::BreakableBrick(float x, float y, float width, float height) {
    shape.setPosition(x, y);
    shape.setSize({width, height});
    shape.setFillColor(sf::Color::Blue);
    shape.setOutlineThickness(1.f);
    shape.setOutlineColor(sf::Color::Black);
}

void BreakableBrick::draw(sf::RenderTarget& target) const {
    if (!destroyed)
        target.draw(shape);
}

sf::FloatRect BreakableBrick::getBounds() const {
    return shape.getGlobalBounds();
}

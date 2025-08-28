#include "UnbreakableBrick.h"

UnbreakableBrick::UnbreakableBrick(float x, float y, float width, float height) {
    shape.setPosition(x, y);
    shape.setSize({width, height});
    shape.setFillColor(sf::Color(128, 128, 128)); // szary
    shape.setOutlineThickness(1.f);
    shape.setOutlineColor(sf::Color::Black);
}

void UnbreakableBrick::draw(sf::RenderTarget& target) const {
    target.draw(shape);
}

sf::FloatRect UnbreakableBrick::getBounds() const {
    return shape.getGlobalBounds();
}

#include "Bullet.h"

Bullet::Bullet(float x, float y, float speedY)
    : speedY(speedY)
{
    shape.setSize({4.f, 10.f});
    shape.setFillColor(sf::Color::White);
    shape.setPosition(x - shape.getSize().x / 2.f, y - shape.getSize().y);
}

void Bullet::update(sf::Time dt) {
    shape.move(0.f, speedY * dt.asSeconds());
}

void Bullet::draw(sf::RenderTarget& target) const {
    target.draw(shape);
}

sf::FloatRect Bullet::getBounds() const {
    return shape.getGlobalBounds();
}

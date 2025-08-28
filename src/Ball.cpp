#include "Ball.h"
#include <cmath>

Ball::Ball(float x, float y, float radius)
    : velocity(200.f, -200.f) {
    shape.setRadius(radius);
    shape.setPosition(x, y);
    shape.setFillColor(sf::Color::Red);
}

void Ball::update(sf::Time deltaTime) {
    shape.move(velocity * deltaTime.asSeconds());
}

void Ball::draw(sf::RenderTarget& target) {
    target.draw(shape);
}

void Ball::bounceX() { velocity.x = -velocity.x; }
void Ball::bounceY() { velocity.y = -velocity.y; }

void Ball::move(float dx, float dy) {
    shape.move(dx, dy);
}

sf::FloatRect Ball::getBounds() const {
    return shape.getGlobalBounds();
}

float Ball::getSpeed() const {
    return std::sqrt(velocity.x * velocity.x + velocity.y * velocity.y);
}

void Ball::setSpeed(float newSpeed) {
    float currentSpeed = getSpeed();
    if (currentSpeed == 0.f) return;
    float scale = newSpeed / currentSpeed;
    velocity *= scale;
}

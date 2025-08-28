#ifndef BALL_H
#define BALL_H

#include <SFML/Graphics.hpp>

class Ball {
public:
    Ball(float x, float y, float radius);

    void update(sf::Time deltaTime);
    void draw(sf::RenderTarget& target);

    void bounceX();
    void bounceY();
    void move(float dx, float dy);

    sf::FloatRect getBounds() const;
    const sf::CircleShape& getShape() const { return shape; }

    sf::Vector2f getVelocity() const { return velocity; }
    void setVelocity(const sf::Vector2f& v) { velocity = v; }

    float getSpeed() const;
    void setSpeed(float newSpeed);

private:
    sf::CircleShape shape;
    sf::Vector2f velocity;
};

#endif //BALL_H

#ifndef BONUSEFFECT_H
#define BONUSEFFECT_H

#include "Platform.h"
#include "Ball.h"
#include <SFML/System/Time.hpp>

enum class BonusCategory {
    PlatformSize,
    BallSpeed,
    PlatformWeapon
};

class BonusEffect {
protected:
    sf::Time duration;
    sf::Time elapsed;

public:
    BonusEffect(sf::Time dur) : duration(dur), elapsed(sf::Time::Zero) {}
    virtual ~BonusEffect() = default;

    virtual BonusCategory getCategory() const = 0;

    virtual void apply(Platform& platform, Ball& ball) = 0;
    virtual void remove(Platform& platform, Ball& ball) = 0;

    bool update(sf::Time dt, Platform& platform, Ball& ball) {
        elapsed += dt;
        if (elapsed >= duration) {
            remove(platform, ball);
            return true;
        }
        return false;
    }
};

#endif // BONUSEFFECT_H

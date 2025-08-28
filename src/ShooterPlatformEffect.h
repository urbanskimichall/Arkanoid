#ifndef SHOOTERPLATFORMEFFECT_H
#define SHOOTERPLATFORMEFFECT_H
#pragma once

#include "BonusEffect.h"

class ShooterPlatformEffect : public BonusEffect {
public:
    ShooterPlatformEffect(sf::Time duration = sf::seconds(10.f));

    BonusCategory getCategory() const override { return BonusCategory::PlatformWeapon; }

    void apply(Platform& platform, Ball& ball) override;
    void remove(Platform& platform, Ball& ball) override;
};

#endif // SHOOTERPLATFORMEFFECT_H


#ifndef BIGGERPLATFORMEFFECT_H
#define BIGGERPLATFORMEFFECT_H

#include "BonusEffect.h"

class BiggerPlatformEffect : public BonusEffect {
    float originalWidth;
public:
    BiggerPlatformEffect() : BonusEffect(sf::seconds(8)) {}

    BonusCategory getCategory() const override { return BonusCategory::PlatformSize; }

    void apply(Platform& platform, Ball&) override;
    void remove(Platform& platform, Ball&) override;
};

#endif

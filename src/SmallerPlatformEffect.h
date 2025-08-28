#ifndef SMALLERPLATFORMEFFECT_H
#define SMALLERPLATFORMEFFECT_H

#include "BonusEffect.h"

class SmallerPlatformEffect : public BonusEffect {
public:
    SmallerPlatformEffect() : BonusEffect(sf::seconds(8)) {}

    BonusCategory getCategory() const override { return BonusCategory::PlatformSize; }

    void apply(Platform& platform, Ball&) override;
    void remove(Platform& platform, Ball&) override;

private:
    float originalWidth;
};

#endif

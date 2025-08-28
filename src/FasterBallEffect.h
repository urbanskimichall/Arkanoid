#ifndef FASTERBALLEFFECT_H
#define FASTERBALLEFFECT_H

#include "BonusEffect.h"

class FasterBallEffect : public BonusEffect {
public:
    FasterBallEffect() : BonusEffect(sf::seconds(8)) {}

    BonusCategory getCategory() const override { return BonusCategory::BallSpeed; }

    void apply(Platform&, Ball& ball) override;
    void remove(Platform&, Ball& ball) override;

private:
    float originalSpeed;
};

#endif


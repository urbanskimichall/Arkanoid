#ifndef SLOWERBALLEFFECT_H
#define SLOWERBALLEFFECT_H

#include "BonusEffect.h"

class SlowerBallEffect : public BonusEffect {
public:
    SlowerBallEffect() : BonusEffect(sf::seconds(8)) {}

    BonusCategory getCategory() const override { return BonusCategory::BallSpeed; }

    void apply(Platform&, Ball& ball) override;
    void remove(Platform&, Ball& ball) override;

private:
    float originalSpeed;
};

#endif

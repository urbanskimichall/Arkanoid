#include "FasterBallEffect.h"

void FasterBallEffect::apply(Platform&, Ball& ball) {
    originalSpeed = ball.getSpeed();
    ball.setSpeed(originalSpeed * 1.3f);
}

void FasterBallEffect::remove(Platform&, Ball& ball) {
    ball.setSpeed(originalSpeed);
}

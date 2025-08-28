#include "SlowerBallEffect.h"

void SlowerBallEffect::apply(Platform&, Ball& ball) {
    originalSpeed = ball.getSpeed();
    ball.setSpeed(originalSpeed * 0.7f);
}

void SlowerBallEffect::remove(Platform&, Ball& ball) {
    ball.setSpeed(originalSpeed);
}

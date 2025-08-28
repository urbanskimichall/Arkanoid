#include "ShooterPlatformEffect.h"
#include "Platform.h"

ShooterPlatformEffect::ShooterPlatformEffect(sf::Time dur)
    : BonusEffect(dur) {}

void ShooterPlatformEffect::apply(Platform& platform, Ball&) {
    platform.enableShooting(true);
}

void ShooterPlatformEffect::remove(Platform& platform, Ball&) {
    platform.enableShooting(false);
}

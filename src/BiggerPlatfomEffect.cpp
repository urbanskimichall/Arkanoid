#include "BiggerPlatformEffect.h"

void BiggerPlatformEffect::apply(Platform& platform, Ball&) {
    originalWidth = platform.getWidth();
    platform.setSize(originalWidth * 1.5f);
}

void BiggerPlatformEffect::remove(Platform& platform, Ball&) {
    platform.setSize(originalWidth);
}

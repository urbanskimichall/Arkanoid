#include "SmallerPlatformEffect.h"

void SmallerPlatformEffect::apply(Platform& platform, Ball&) {
    originalWidth = platform.getWidth();
    platform.setSize(originalWidth * 0.7f);
}

void SmallerPlatformEffect::remove(Platform& platform, Ball&) {
    platform.setSize(originalWidth);
}

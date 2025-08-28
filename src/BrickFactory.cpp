#include "BrickFactory.h"

std::unique_ptr<Brick> BrickFactory::createBrick(
    const std::string& type, float x, float y, float w, float h
) {
    if (type == "B")
        return std::make_unique<BreakableBrick>(x, y, w, h);
    else if (type == "U")
        return std::make_unique<UnbreakableBrick>(x, y, w, h);
    // tutaj mogę dodać kolejne Bricki
    return nullptr;
}


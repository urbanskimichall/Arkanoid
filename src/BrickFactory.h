#ifndef BRICKFACTORY_H
#define BRICKFACTORY_H

#include "Brick.h"
#include "BreakableBrick.h"
#include "UnbreakableBrick.h"
#include <memory>
#include <string>

class BrickFactory {
public:
    static std::unique_ptr<Brick> createBrick(
        const std::string& type, float x, float y, float w, float h
    );
};

#endif // BRICKFACTORY_H


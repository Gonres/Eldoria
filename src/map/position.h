//
// Created by Lukyn on 27.11.2024.
//

#ifndef POSITION_H
#define POSITION_H
#include <cmath>

struct Position {
    unsigned int x;
    unsigned int y;

    unsigned int getDistanceX(const Position otherPosition) const {
        return abs(static_cast<int>(x - otherPosition.x));
    }

    unsigned int getDistanceY(const Position otherPosition) const {
        return abs(static_cast<int>(y - otherPosition.y));
    }

    // Check if player is in range 1 of another object.
    bool isInRangeOfOne(const Position otherPosition) const {
        return getDistanceX(otherPosition) <= 1 && getDistanceY(otherPosition) <= 1;
    }
};

#endif //POSITION_H

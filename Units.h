#pragma once

#include "Vec3D.h"
#include "Constants.h"

class Unit{
public:
    Vec3D pos;
};

class MovingUnit: public Unit{
public:
    Vec3D velocity;
    void move(double dt);
};

class Ball: public MovingUnit{
};

class Robot: public MovingUnit{
    double radius;
    double radius_change_speed{0};
};

class NitroPack: public Unit{
    int respawn_ticks{0};
    void tick();
    void take();
};
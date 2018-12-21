#pragma once

#include "Vec3D.h"
#include "Constants.h"
#include "model/Ball.h"
#include "model/Robot.h"
#include "model/NitroPack.h"

class Unit{
public:
    Vec3D pos;
};

class MovingUnit: public Unit{
public:
    Vec3D velocity;
    void move(double dt);
};

class BallUnit: public MovingUnit{
public:
    void update(const model::Ball& original);
};

class RobotUnit: public MovingUnit{
public:
    double radius;
    double radius_change_speed{0};

    bool touch;
    Vec3D touch_normal;
};

class NitroPackUnit: public Unit{
    int respawn_ticks{0};
    void tick();
    void take();
};
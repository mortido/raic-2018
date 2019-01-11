#pragma once

#include "Vec3D.h"
#include "Constants.h"
#include "model/Ball.h"
#include "model/Robot.h"
#include "model/NitroPack.h"

// -------------------- UNIT -------------------- //

class Unit {
public:
    Vec3D pos;
};

class MovingUnit : public Unit {
public:
    Vec3D velocity;

    void move(double dt);

    void move_no_grav(double dt);

    void move_only_grav(double dt);
};

inline void MovingUnit::move(double dt) {
    velocity.clamp(MAX_ENTITY_SPEED);

    pos += velocity * dt;
    double speed_change = GRAVITY * dt;

    pos.y -= speed_change * dt / 2.0;
    velocity.y -= speed_change;
}

inline void MovingUnit::move_no_grav(double dt) {
    velocity.clamp(MAX_ENTITY_SPEED);
    pos += velocity * dt;
}

inline void MovingUnit::move_only_grav(double dt) {
    pos.y -= GRAVITY * dt * dt / 2.0;
    velocity.y -= GRAVITY * dt;
}



// -------------------- BALL -------------------- //

class BallUnit : public MovingUnit {
public:
    bool precise_calc{false};
    void update(const model::Ball &original);
};

inline void BallUnit::update(const model::Ball &original) {
    pos.x = original.x;
    pos.y = original.y;
    pos.z = original.z;

    velocity.x = original.velocity_x;
    velocity.y = original.velocity_y;
    velocity.z = original.velocity_z;
}

// -------------------- ROBOT -------------------- //

class RobotUnit : public MovingUnit {
public:
    double radius;
    double radius_change_speed{0};
    Vec3D target_velocity;
    bool use_nitro;

    double nitro;

    bool touch;
    Vec3D touch_normal;
};

// -------------------- NITRO -------------------- //

class NitroPackUnit : public Unit {
public:
    int respawn_ticks{0};

    void tick();

    void take();
};

inline void NitroPackUnit::tick() {
    if (respawn_ticks > 0) {
        respawn_ticks--;
    }
}

inline void NitroPackUnit::take() {
    respawn_ticks = NITRO_PACK_RESPAWN_TICKS;
}
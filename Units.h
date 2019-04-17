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
    velocity.clamp(CONST_MAX_ENTITY_SPEED);

    pos += velocity * dt;
    double speed_change = CONST_GRAVITY * dt;

    pos.y -= speed_change * dt / 2.0;
    velocity.y -= speed_change;
}

inline void MovingUnit::move_no_grav(double dt) {
    velocity.clamp(CONST_MAX_ENTITY_SPEED);
    pos += velocity * dt;
}

inline void MovingUnit::move_only_grav(double dt) {
    pos.y -= CONST_GRAVITY * dt * dt / 2.0;
    velocity.y -= CONST_GRAVITY * dt;
}



// -------------------- BALL -------------------- //

class BallUnit : public MovingUnit {
public:
    bool precise_calc{false};

    void update(const model::Ball &original);

    void update_and_compare(const model::Ball &original);
};

#include <iostream>

inline void BallUnit::update_and_compare(const model::Ball &original) {
    Vec3D dp = pos - Vec3D(original.x, original.y, original.z);
    Vec3D dv = velocity - Vec3D(original.velocity_x, original.velocity_y, original.velocity_z);

    if (dp.length() > 1e-10 || dv.length() * CONST_TICK_DT > 1e-10) {
        std::cout << "BALL pos ("
                  << (dp.x) << ", "
                  << (dp.y) << ", "
                  << (dp.z)
                  << ") vel ("
                  << (dv.x) << ", "
                  << (dv.y) << ", "
                  << (dv.z)
                  << ")" << std::endl;
    }
    update(original);
}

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
    Vec3D target_ground_velocity;
    bool use_nitro;

    bool precise_calc;

    double nitro;

    bool touch;
    Vec3D touch_normal;

    int ball_hits{0};
    double score{0};
    int hit_ball_last_tick{0};

    void update(const model::Robot &original);

    void update_and_compare(const model::Robot &original);
};

inline void RobotUnit::update_and_compare(const model::Robot &original) {
    Vec3D dp = pos - Vec3D(original.x, original.y, original.z);
    Vec3D dv = velocity - Vec3D(original.velocity_x, original.velocity_y, original.velocity_z);

    if (dp.length() > 1e-10 || dv.length() * CONST_TICK_DT > 1e-10) {
        std::cout << "ROBOT pos ("
                  << (dp.x) << ", "
                  << (dp.y) << ", "
                  << (dp.z)
                  << ") vel ("
                  << (dv.x) << ", "
                  << (dv.y) << ", "
                  << (dv.z)
                  << ")" << std::endl;
    }
    update(original);
}

inline void RobotUnit::update(const model::Robot &original) {
    nitro = original.nitro_amount;
    touch = original.touch;
    touch_normal.x = original.touch_normal_x;
    touch_normal.y = original.touch_normal_y;
    touch_normal.z = original.touch_normal_z;

    velocity.x = original.velocity_x;
    velocity.y = original.velocity_y;
    velocity.z = original.velocity_z;
    pos.x = original.x;
    pos.y = original.y;
    pos.z = original.z;

    target_velocity = velocity; // TODO: !!!

    ball_hits = 0;
    score = 0.0;
}

// -------------------- NITRO -------------------- //

class NitroPackUnit : public Unit {
public:
    int respawn_ticks{0};

    void update(const model::NitroPack &original);

    void tick();

    void take();
};

inline void NitroPackUnit::tick() {
    if (respawn_ticks > 0) {
        respawn_ticks--;
    }
}

inline void NitroPackUnit::take() {
    respawn_ticks = CONST_NITRO_PACK_RESPAWN_TICKS;
}

inline void NitroPackUnit::update(const model::NitroPack &original) {
    respawn_ticks = original.respawn_ticks;
    pos.x = original.x;
    pos.y = original.y;
    pos.z = original.z;
}

#include "Units.h"

// -------------------- UNIT -------------------- //

void MovingUnit::move(double dt){
    velocity.clamp(MAX_ENTITY_SPEED);

    pos += velocity * dt;
    pos.y -= GRAVITY * dt * dt / 2;
    velocity.y -= GRAVITY * dt;
}

// -------------------- BALL -------------------- //

void BallUnit::update(const model::Ball &original) {
    pos.x = original.x;
    pos.y = original.y;
    pos.z = original.z;

    velocity.x = original.velocity_x;
    velocity.y = original.velocity_y;
    velocity.z = original.velocity_z;
}

// -------------------- ROBOT -------------------- //



// -------------------- NITRO -------------------- //

void NitroPackUnit::tick() {
    if (respawn_ticks > 0){
        respawn_ticks --;
    }
}

void NitroPackUnit::take() {
    respawn_ticks = NITRO_PACK_RESPAWN_TICKS;
}



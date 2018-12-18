#include "Units.h"

// -------------------- UNIT -------------------- //

void MovingUnit::move(double dt){
    this->velocity.clamp(MAX_ENTITY_SPEED);

    this->pos += this->velocity * dt;
    this->pos.y -= GRAVITY * dt * dt / 2;
    this->velocity.y -= GRAVITY * dt;
}

// -------------------- BALL -------------------- //

Ball::Ball() {

}

// -------------------- ROBOT -------------------- //


// -------------------- NITRO -------------------- //

void NitroPack::tick() {
    if (this->respawn_ticks > 0){
        this->respawn_ticks --;
    }
}

void NitroPack::take() {
    this->respawn_ticks = NITRO_PACK_RESPAWN_TICKS;
}

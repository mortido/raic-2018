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

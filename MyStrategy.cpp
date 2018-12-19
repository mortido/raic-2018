#include "MyStrategy.h"

MyStrategy::MyStrategy() {}

void
MyStrategy::act(const model::Robot &me, const model::Rules &rules, const model::Game &game, model::Action &action) {

    if (last_tick == -1) {
        init(rules, game);
    }

    // TODO: detect restart.

    if (last_tick != game.current_tick) {
        move(game);
    }
    last_tick = game.current_tick;

    // TODO: apply best moves.
}

void MyStrategy::init(const model::Rules &rules, const model::Game &world) {
    // TODO: init simulation
}

#include <iostream>

void collide_ball_with_arena(BallUnit ball){

//    let distance, normal = dan_to_arena(e.position)
//    double penetration = BALL_RADIUS - distance
//    if (penetration > 0)
//    ball.pos += penetration * normal;
//    double velocity = ball.velocity * normal;
//    if (velocity < 0) {
//        ball.velocity -= (1.0 + BALL_ARENA_E) * velocity * normal;
//    }

}

void MyStrategy::move(const model::Game &world) {
    // TODO: find best moves and store them.

    for (int i = 0; i < MICROTICKS_PER_TICK; i++) {
        ball.move(1.0 / TICKS_PER_SECOND / MICROTICKS_PER_TICK);
        collide_ball_with_arena(ball);

//        if abs(ball.position.z) > arena.depth / 2 + ball.radius:
//        goal_scored()
    }

    double diff = (ball.pos - Vec3D(world.ball.x, world.ball.y, world.ball.z)).length();

    std::cout << world.current_tick << " diff " << diff << std::endl;

    if (diff > 1e-7) {
        ball.update(world.ball);
    }
}




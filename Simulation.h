#pragma once

#include "Units.h"
#include "ArenaHelper.h"

class Simulation {
public:
    ArenaHelper arena;

    void collide_ball_with_arena(BallUnit &ball);
//    void collide_robot_with_arena(RobotUnit& robot);
//
//    void collide_ball_with_robot(BallUnit& ball, RobotUnit& robot);
//    void collide_robot_with_robot(RobotUnit& a, RobotUnit& b);

    void simulate_ball(BallUnit &ball, int ticks);
};

inline void Simulation::collide_ball_with_arena(BallUnit &ball) {
    auto dan = arena.dan_to_arena(ball.pos);
    if (dan.first < BALL_RADIUS) {
        double penetration = BALL_RADIUS - dan.first;
        double velocity = ball.velocity * dan.second;
        ball.pos += penetration * dan.second;
        if (velocity < 0) {
            ball.velocity -= (1.0 + BALL_ARENA_E) * velocity * dan.second;
        }
    }
}

inline void Simulation::simulate_ball(BallUnit &ball, int ticks) {

    double tick_dt = 1.0 / TICKS_PER_SECOND;
    double microtick_dt = tick_dt / MICROTICKS_PER_TICK;

    for (int k = 0; k < ticks; k++) {
        // TODO: add check for players.
//        BallUnit ball2 = ball;
//        ball2.move(tick_dt);
//
//        auto dan = arena.dan_to_arena(ball2.pos);
//
//        if (dan.first <= BALL_RADIUS || (ball.velocity.y > 0) != (ball2.velocity.y > 0)) {// + ball.velocity.length() * tick_dt) {
            for (int i = 0; i < MICROTICKS_PER_TICK; i++) {
                ball.move(microtick_dt);
                collide_ball_with_arena(ball);
            }
//        } else {
//            ball.move(tick_dt);
//        }
    }
}

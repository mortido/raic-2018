#pragma once

#include "Units.h"
#include "ArenaHelper.h"

class Simulation {
public:
    ArenaHelper arena;
//    int counter = 0;

    void collide_ball_with_arena(BallUnit &ball);
//    void collide_robot_with_arena(RobotUnit& robot);
//
//    void collide_ball_with_robot(BallUnit& ball, RobotUnit& robot);
//    void collide_robot_with_robot(RobotUnit& a, RobotUnit& b);

    void simulate_ball(BallUnit &ball, int ticks);
};

inline void Simulation::collide_ball_with_arena(BallUnit &ball) {
    auto dan = arena.dan_to_arena(ball.pos);
    if (dan.first < BALL_RADIUS - 1e-12) {
        double penetration = BALL_RADIUS - dan.first;
        double velocity = ball.velocity * dan.second;
        ball.pos += penetration * dan.second;
        if (velocity < 0) {
            ball.velocity -= (1.0 + BALL_ARENA_E) * velocity * dan.second;
        }
//        counter ++;
    }
}

inline void Simulation::simulate_ball(BallUnit &ball, int ticks) {

    double tick_dt = 1.0 / TICKS_PER_SECOND;
    double microtick_dt = tick_dt / MICROTICKS_PER_TICK;

    for (int k = 0; k < ticks; k++) {
        // TODO: add check for players.
//        BallUnit ball2 = ball;
//        ball2.move_no_grav(tick_dt);
//        BallUnit ball3 = ball2;
//        ball3.move_only_grav(tick_dt);

        BallUnit ball3 = ball;
        ball3.move(tick_dt);

//        auto dan2 = arena.dan_to_arena(ball2.pos);
        auto dan3 = arena.dan_to_arena(ball3.pos);

//        (3.37508e-14, 2.35367e-14, 1.11244e-13) sum pos error
//        (8.17308e-13, 5.60784e-13, 7.62509e-13) sum vel error

        if (dan3.first < BALL_RADIUS) { //(dan2.first <= BALL_RADIUS || dan3.first < BALL_RADIUS) {
            for (int i = 0; i < MICROTICKS_PER_TICK; i++) {
                ball.move(microtick_dt);
                collide_ball_with_arena(ball);
            }
        } else {

            double temp = dan3.first - BALL_RADIUS;
//            temp = temp * temp;

//            if (temp <= ball3.velocity.sq_length() * tick_dt * tick_dt) {
            if (temp <= ball3.velocity * dan3.second * tick_dt) {
                for (int i = 0; i < MICROTICKS_PER_TICK; i++) {
                    ball.move(microtick_dt);
                    collide_ball_with_arena(ball);
                }
            } else {
//                counter = 0;
//                for (int i = 0; i < MICROTICKS_PER_TICK; i++) {
//                    ball.move(microtick_dt);
//                    collide_ball_with_arena(ball);
//                }
//                if(counter){
//                    int y=0;
//                }
//            ball.move(tick_dt);
                ball.pos = ball3.pos;
                ball.velocity = ball3.velocity;
            }

        }
    }
}

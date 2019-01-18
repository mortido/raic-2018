#pragma once

#include <vector>

#include "Units.h"
#include "ArenaHelper.h"

using namespace std;

class SimulationPrecise {
public:
    ArenaHelper arena;
    vector<RobotUnit &> precise;
    vector<RobotUnit &> not_precise;
//    int counter = 0;

    void collide_ball_with_arena(BallUnit &ball);

    void collide_robot_with_ball(RobotUnit &robot, BallUnit &ball, double hit_e_plus_1);

    void collide_robot_with_robot(RobotUnit &robot_a, RobotUnit &robot_b, double hit_e_plus_1);

    bool collide_robot_with_robot_bool(RobotUnit &robot_a, RobotUnit &robot_b, double hit_e_plus_1);

    void collide_robot_with_arena(RobotUnit &robot);

    void simulate_ball(BallUnit &ball, int ticks);

    void simulate_tick(vector<RobotUnit> &robots, BallUnit &ball, vector<NitroPackUnit> &nitro_paks);
};

inline void
SimulationPrecise::simulate_tick(vector<RobotUnit> &robots, BallUnit &ball, vector<NitroPackUnit> &nitro_paks) {

    for (RobotUnit &robot:robots) {
        robot.radius = robot.radius_change_speed > 0.0 ? ROBOT_MAX_RADIUS : ROBOT_MIN_RADIUS;
        robot.target_ground_velocity = clamp(robot.target_velocity, ROBOT_MAX_GROUND_SPEED);
    }

    precise.clear();
    ball.precise_calc = false;
    BallUnit ball3 = ball;
    ball3.move(TICK_DT);
    auto dan3 = arena.dan_to_arena(ball3.pos);
    if (dan3.first < BALL_RADIUS) { //(dan2.first <= BALL_RADIUS || dan3.first < BALL_RADIUS) {
        ball.precise_calc = true;
    } else {
        double temp = dan3.first - BALL_RADIUS;
        if (temp <= ball3.velocity * dan3.second * TICK_DT) {
            ball.precise_calc = true;
        } else {
            for (int k = 1; k < robots.size(); k++) {
                auto delta_position = robots[k].pos - ball.pos;
                double d = delta_position.length();
                delta_position /= d;

                double delta_velocity = robots[k].velocity * delta_position + abs(ball.velocity * delta_position)
                                        + robots[k].radius_change_speed + 3.;
                if (delta_velocity / 60.0 >= d - robots[k].radius - BALL_RADIUS) {
                    ball.precise_calc = true;
                    precise.push_back(robots[k]);
                }
            }

            if (!ball.precise_calc) {
                ball.pos = ball3.pos;
                ball.velocity = ball3.velocity;
            }
        }
    }


    // TODO: //////////////////////////////////////////////////////////////////////////////////////

    for (auto &robot:robots) {
        if (robot.precise_calc) {
            continue;
        }
        if (robot.touch && robot.touch_normal.y > 0.0) {
            Vec3D target_velocity_change = robot.target_ground_velocity;
            double l;
            if (robot.touch_normal.y == 1.0) {
//                    target_velocity_change = ;
                target_velocity_change.y = 0.0;
                target_velocity_change -= robot.velocity;

                l = target_velocity_change.x * target_velocity_change.x
                    + target_velocity_change.z * target_velocity_change.z;
            } else {
                target_velocity_change = robot.touch_normal;
                target_velocity_change *= -(robot.touch_normal * robot.target_ground_velocity);
                target_velocity_change += robot.target_ground_velocity;
                target_velocity_change -= robot.velocity;

                l = target_velocity_change.sq_length();
            }

            if (l > 0) {//1e-13) {
                double max_change = MICROTICK_100_DT * ROBOT_ACCELERATION * robot.touch_normal.y;
                if (l > max_change * max_change) {
                    l = sqrt(l);
                    target_velocity_change *= max_change / l;
                }
                robot.velocity += target_velocity_change;
            }
        }

        if (robot.use_nitro && robot.nitro > 0) {
            Vec3D target_velocity_change = robot.target_velocity;
            target_velocity_change -= robot.velocity;

            double l = target_velocity_change.sq_length();
            if (l > 0) {//1e-13) {
                l = sqrt(l);
                double max_change = fmin(ROBOT_NITRO_ACCELERATION * MICROTICK_100_DT,
                                         robot.nitro * NITRO_POINT_VELOCITY_CHANGE);

                if (l > max_change) {
                    target_velocity_change *= max_change / l;
                    l = max_change;
                }

                robot.velocity += target_velocity_change;
                robot.nitro -= l / NITRO_POINT_VELOCITY_CHANGE;
            }
        }

        robot.move(MICROTICK_100_DT);
    }

    for (int k = 1; k < robots.size(); k++) {
        if (robots[k].precise_calc) {
            continue;
        }
        for (int j = 0; j < k; j++) {
            if (robots[j].precise_calc) {
                continue;
            }
            collide_robot_with_robot(robots[k], robots[j], MAX_HIT_E_PLUS_1); // TODO: HIT_E_CHANGE

        }
    }

    for (auto &robot:robots) {
        if (robot.precise_calc) {
            continue;
        }
        collide_robot_with_arena(robot);
    }


    // TODO: //////////////////////////////////////////////////////////////////////////////////////


    if (ball.precise_calc) {

        for (int i = 0; i < MICROTICKS_PER_TICK; i++) {
            //    shuffle(robots)
            for (auto &robot:precise) {

                if (robot.touch && robot.touch_normal.y > 0.0) {
                    Vec3D target_velocity_change = robot.target_ground_velocity;
                    double l;
                    if (robot.touch_normal.y == 1.0) {
//                    target_velocity_change = ;
                        target_velocity_change.y = 0.0;
                        target_velocity_change -= robot.velocity;

                        l = target_velocity_change.x * target_velocity_change.x
                            + target_velocity_change.z * target_velocity_change.z;
                    } else {
                        target_velocity_change = robot.touch_normal;
                        target_velocity_change *= -(robot.touch_normal * robot.target_ground_velocity);
                        target_velocity_change += robot.target_ground_velocity;
                        target_velocity_change -= robot.velocity;

                        l = target_velocity_change.sq_length();
                    }

                    if (l > 0) {//1e-13) {
                        double max_change = MICROTICK_100_DT * ROBOT_ACCELERATION * robot.touch_normal.y;
                        if (l > max_change * max_change) {
                            l = sqrt(l);
                            target_velocity_change *= max_change / l;
                        }
                        robot.velocity += target_velocity_change;
                    }
                }

                if (robot.use_nitro && robot.nitro > 0) {
                    Vec3D target_velocity_change = robot.target_velocity;
                    target_velocity_change -= robot.velocity;

                    double l = target_velocity_change.sq_length();
                    if (l > 0) {//1e-13) {
                        l = sqrt(l);
                        double max_change = fmin(ROBOT_NITRO_ACCELERATION * MICROTICK_100_DT,
                                                 robot.nitro * NITRO_POINT_VELOCITY_CHANGE);

                        if (l > max_change) {
                            target_velocity_change *= max_change / l;
                            l = max_change;
                        }

                        robot.velocity += target_velocity_change;
                        robot.nitro -= l / NITRO_POINT_VELOCITY_CHANGE;
                    }
                }

                robot.move(MICROTICK_100_DT);
            }

            ball.move(MICROTICK_100_DT);
            for (int k = 1; k < robots.size(); k++) {
                for (int j = 0; j < k; j++) {
                    collide_robot_with_robot(robots[k], robots[j], MAX_HIT_E_PLUS_1); // TODO: HIT_E_CHANGE
                }
            }

            for (auto &robot:precise) {
                collide_robot_with_ball(robot, ball, MAX_HIT_E_PLUS_1); // TODO: HIT_E_CHANGE
                collide_robot_with_arena(robot);
            }

            collide_ball_with_arena(ball);
        }
    }

    for (auto &pack:nitro_paks) {
        pack.tick();
    }
}


inline void SimulationPrecise::collide_robot_with_ball(RobotUnit &robot, BallUnit &ball, double hit_e_plus_1) {
    auto delta_position = ball.pos - robot.pos;
    double sq_distance = delta_position.sq_length();
    if (sq_distance < ROBOT_AND_BALL_R_2) {
        double distance = sqrt(sq_distance);
        double penetration = ROBOT_AND_BALL_R - distance;

        delta_position /= distance;
        robot.pos -= delta_position * penetration * K_ROBOT_WITH_BALL;
        ball.pos += delta_position * penetration * K_BALL_WITH_ROBOT;
        double delta_velocity = (ball.velocity - robot.velocity) * delta_position - robot.radius_change_speed;
        if (delta_velocity < 0) {
            delta_position *= delta_velocity * hit_e_plus_1;
            robot.velocity += delta_position * K_ROBOT_WITH_BALL;
            ball.velocity -= delta_position * K_BALL_WITH_ROBOT;
        }
    }
}

inline void SimulationPrecise::collide_robot_with_robot(RobotUnit &robot_a, RobotUnit &robot_b, double hit_e_plus_1) {
    auto delta_position = robot_b.pos - robot_a.pos;
    double sq_distance = delta_position.sq_length();
    if (sq_distance < ROBOT_AND_ROBOT_R_2) {
        double distance = sqrt(sq_distance);
        double penetration = ROBOT_AND_ROBOT_R - distance;

        delta_position /= distance;
        robot_a.pos -= delta_position * penetration * K_ROBOT_WITH_ROBOT;
        robot_b.pos += delta_position * penetration * K_ROBOT_WITH_ROBOT;
        double delta_velocity = (robot_b.velocity - robot_a.velocity) * delta_position
                                - robot_a.radius_change_speed - robot_b.radius_change_speed;
        if (delta_velocity < 0) {
            delta_position *= delta_velocity * hit_e_plus_1;
            robot_a.velocity += delta_position * K_ROBOT_WITH_ROBOT;
            robot_b.velocity -= delta_position * K_ROBOT_WITH_ROBOT;
        }
    }
}

inline bool
SimulationPrecise::collide_robot_with_robot_bool(RobotUnit &robot_a, RobotUnit &robot_b, double hit_e_plus_1) {
    auto delta_position = robot_b.pos - robot_a.pos;
    double sq_distance = delta_position.sq_length();
    if (sq_distance < ROBOT_AND_ROBOT_R_2) {
        double distance = sqrt(sq_distance);
        double penetration = ROBOT_AND_ROBOT_R - distance;

        delta_position /= distance;
        robot_a.pos -= delta_position * penetration * K_ROBOT_WITH_ROBOT;
        robot_b.pos += delta_position * penetration * K_ROBOT_WITH_ROBOT;
        double delta_velocity = (robot_b.velocity - robot_a.velocity) * delta_position
                                - robot_a.radius_change_speed - robot_b.radius_change_speed;
        if (delta_velocity < 0) {
            delta_position *= delta_velocity * hit_e_plus_1;
            robot_a.velocity += delta_position * K_ROBOT_WITH_ROBOT;
            robot_b.velocity -= delta_position * K_ROBOT_WITH_ROBOT;
        }
        return true;
    }

    return false;
}

inline void SimulationPrecise::collide_ball_with_arena(BallUnit &ball) {
    auto dan = arena.dan_to_arena(ball.pos);
    if (dan.first < BALL_RADIUS - 1e-12) {
        double penetration = BALL_RADIUS - dan.first;
        double velocity = ball.velocity * dan.second;
        ball.pos += penetration * dan.second;
        if (velocity < 0) {
            ball.velocity -= BALL_ARENA_E_PLUS_1 * velocity * dan.second;
        }
//        counter ++;
    }
}

inline void SimulationPrecise::collide_robot_with_arena(RobotUnit &robot) {
    auto dan = arena.dan_to_arena(robot.pos);
    if (dan.first < robot.radius - 1e-12) {

        if (robot.radius_change_speed == 0 && dan.second.y == 1.0) {
            // Most frequent case.
            robot.pos.y = robot.radius;
            robot.velocity.y = 0.0;
        } else {
            double penetration = robot.radius - dan.first;
            double velocity = robot.velocity * dan.second - robot.radius_change_speed;
            robot.pos += penetration * dan.second;
            if (velocity < 0) {
                robot.velocity -= velocity * dan.second;
            }
        }
//        counter ++;
        robot.touch = true;
        robot.touch_normal = dan.second;
    } else {// if(dan.first != robot.radius){
        robot.touch = false;
    }
}

inline void SimulationPrecise::simulate_ball(BallUnit &ball, int ticks) {

    for (int k = 0; k < ticks; k++) {
        // TODO: add check for players.
//        BallUnit ball2 = ball;
//        ball2.move_no_grav(tick_dt);
//        BallUnit ball3 = ball2;
//        ball3.move_only_grav(tick_dt);

        BallUnit ball3 = ball;
        ball3.move(TICK_DT);

//        auto dan2 = arena.dan_to_arena(ball2.pos);
        auto dan3 = arena.dan_to_arena(ball3.pos);

//        (3.37508e-14, 2.35367e-14, 1.11244e-13) sum pos error
//        (8.17308e-13, 5.60784e-13, 7.62509e-13) sum vel error

        if (dan3.first < BALL_RADIUS) { //(dan2.first <= BALL_RADIUS || dan3.first < BALL_RADIUS) {
            for (int i = 0; i < MICROTICKS_PER_TICK; i++) {
                ball.move(MICROTICK_100_DT);
                collide_ball_with_arena(ball);
            }
        } else {

            double temp = dan3.first - BALL_RADIUS;
//            temp = temp * temp;

//            if (temp <= ball3.velocity.sq_length() * tick_dt * tick_dt) {
            if (temp <= ball3.velocity * dan3.second * TICK_DT) {
                for (int i = 0; i < MICROTICKS_PER_TICK; i++) {
                    ball.move(MICROTICK_100_DT);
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

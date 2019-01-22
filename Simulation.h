#pragma once

#include <vector>

#include "Units.h"
#include "ArenaHelper.h"

using namespace std;

class Simulation {
public:
    ArenaHelper arena;
//    int counter = 0;

    void collide_ball_with_arena(BallUnit &ball);

    void collide_robot_with_ball(RobotUnit &robot, BallUnit &ball, double hit_e_plus_1);

    void collide_robot_with_robot(RobotUnit &robot_a, RobotUnit &robot_b, double hit_e_plus_1);

    bool collide_robot_with_robot_bool(RobotUnit &robot_a, RobotUnit &robot_b, double hit_e_plus_1);

    void collide_robot_with_arena(RobotUnit &robot);

    void simulate_ball(BallUnit &ball);

    void simulate_tick(vector<RobotUnit> &robots, BallUnit &ball);

    void simulate_tick_precise(vector<RobotUnit> &robots, BallUnit &ball, vector<NitroPackUnit> &nitro_paks);

};

inline void Simulation::simulate_tick(vector<RobotUnit> &robots, BallUnit &ball) {

    for (RobotUnit &robot:robots) {
        robot.radius = robot.radius_change_speed > 0.0 ? CONST_ROBOT_MAX_RADIUS : CONST_ROBOT_MIN_RADIUS;
        robot.target_ground_velocity = clamp(robot.target_velocity, CONST_ROBOT_MAX_GROUND_SPEED);
    }


    for (auto &robot:robots) {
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
                double max_change = CONST_TICK_DT * CONST_ROBOT_ACCELERATION * robot.touch_normal.y;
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
                double max_change = fmin(CONST_ROBOT_NITRO_ACCELERATION * CONST_TICK_DT,
                                         robot.nitro * CONST_NITRO_POINT_VELOCITY_CHANGE);

                if (l > max_change) {
                    target_velocity_change *= max_change / l;
                    l = max_change;
                }

                robot.velocity += target_velocity_change;
                robot.nitro -= l / CONST_NITRO_POINT_VELOCITY_CHANGE;
            }
        }

        robot.move(CONST_TICK_DT);
    }

    ball.move(CONST_TICK_DT);
    for (int k = 1; k < robots.size(); k++) {
        for (int j = 0; j < k; j++) {
            collide_robot_with_robot(robots[k], robots[j], CONST_MAX_HIT_E_PLUS_1);
        }
    }

    for (auto &robot:robots) {
        collide_robot_with_ball(robot, ball, CONST_MAX_HIT_E_PLUS_1);
        collide_robot_with_arena(robot);
    }

    collide_ball_with_arena(ball);

//    for (auto &robot:robots) {
//        if (robot.nitro == MAX_NITRO_AMOUNT) {
//            continue;
//        }
//
//        for (auto &pack: nitro_paks) {
//            if (pack.respawn_ticks == 0 &&
//                (robot.pos - pack.pos).sq_length() < (robot.radius + NITRO_PACK_RADIUS)
//                                                     * (robot.radius + NITRO_PACK_RADIUS)) {
//                robot.nitro = MAX_NITRO_AMOUNT;
//                pack.take();
//            }
//
//        }
//    }
//
//    for (auto &pack:nitro_paks) {
//        pack.tick();
//    }
}

inline void
Simulation::simulate_tick_precise(vector<RobotUnit> &robots, BallUnit &ball, vector<NitroPackUnit> &nitro_paks) {

    for (RobotUnit &robot:robots) {
        robot.radius = robot.radius_change_speed > 0.0 ? CONST_ROBOT_MAX_RADIUS : CONST_ROBOT_MIN_RADIUS;
        robot.target_ground_velocity = clamp(robot.target_velocity, CONST_ROBOT_MAX_GROUND_SPEED);
    }

    for (int i = 0; i < CONST_MICROTICKS_PER_TICK; i++) {
        //    shuffle(robots)
        for (auto &robot:robots) {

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
                    double max_change = CONST_MICROTICK_100_DT * CONST_ROBOT_ACCELERATION * robot.touch_normal.y;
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
                    double max_change = fmin(CONST_ROBOT_NITRO_ACCELERATION * CONST_MICROTICK_100_DT,
                                             robot.nitro * CONST_NITRO_POINT_VELOCITY_CHANGE);

                    if (l > max_change) {
                        target_velocity_change *= max_change / l;
                        l = max_change;
                    }

                    robot.velocity += target_velocity_change;
                    robot.nitro -= l / CONST_NITRO_POINT_VELOCITY_CHANGE;
                }
            }

            robot.move(CONST_MICROTICK_100_DT);
        }

        ball.move(CONST_MICROTICK_100_DT);
        for (int k = 1; k < robots.size(); k++) {
            for (int j = 0; j < k; j++) {
                collide_robot_with_robot(robots[k], robots[j], CONST_MEAN_HIT_E_PLUS_1); // TODO: HIT_E_CHANGE
            }
        }

        for (auto &robot:robots) {
            collide_robot_with_ball(robot, ball, CONST_MEAN_HIT_E_PLUS_1); // TODO: HIT_E_CHANGE
            collide_robot_with_arena(robot);
        }

        collide_ball_with_arena(ball);
    }

    for (auto &pack:nitro_paks) {
        pack.tick();
    }
}


inline void Simulation::collide_robot_with_ball(RobotUnit &robot, BallUnit &ball, double hit_e_plus_1) {
    auto delta_position = ball.pos - robot.pos;
    double sq_distance = delta_position.sq_length();
    if (sq_distance < CONST_ROBOT_AND_BALL_R_2) {
        double distance = sqrt(sq_distance);
        double penetration = CONST_ROBOT_AND_BALL_R - distance;

        delta_position /= distance;
        robot.pos -= delta_position * penetration * CONST_K_ROBOT_WITH_BALL;
        ball.pos += delta_position * penetration * CONST_K_BALL_WITH_ROBOT;
        double delta_velocity = (ball.velocity - robot.velocity) * delta_position - robot.radius_change_speed;
        if (delta_velocity < 0) {
            delta_position *= delta_velocity * hit_e_plus_1;
            robot.velocity += delta_position * CONST_K_ROBOT_WITH_BALL;
            ball.velocity -= delta_position * CONST_K_BALL_WITH_ROBOT;
        }
    }
}

inline void Simulation::collide_robot_with_robot(RobotUnit &robot_a, RobotUnit &robot_b, double hit_e_plus_1) {
    auto delta_position = robot_b.pos - robot_a.pos;
    double sq_distance = delta_position.sq_length();
    if (sq_distance < CONST_ROBOT_AND_ROBOT_R_2) {
        double distance = sqrt(sq_distance);
        double penetration = CONST_ROBOT_AND_ROBOT_R - distance;

        delta_position /= distance;
        robot_a.pos -= delta_position * penetration * CONST_K_ROBOT_WITH_ROBOT;
        robot_b.pos += delta_position * penetration * CONST_K_ROBOT_WITH_ROBOT;
        double delta_velocity = (robot_b.velocity - robot_a.velocity) * delta_position
                                - robot_a.radius_change_speed - robot_b.radius_change_speed;
        if (delta_velocity < 0) {
            delta_position *= delta_velocity * hit_e_plus_1;
            robot_a.velocity += delta_position * CONST_K_ROBOT_WITH_ROBOT;
            robot_b.velocity -= delta_position * CONST_K_ROBOT_WITH_ROBOT;
        }
    }
}

inline bool Simulation::collide_robot_with_robot_bool(RobotUnit &robot_a, RobotUnit &robot_b, double hit_e_plus_1) {
    auto delta_position = robot_b.pos - robot_a.pos;
    double sq_distance = delta_position.sq_length();
    if (sq_distance < CONST_ROBOT_AND_ROBOT_R_2) {
        double distance = sqrt(sq_distance);
        double penetration = CONST_ROBOT_AND_ROBOT_R - distance;

        delta_position /= distance;
        robot_a.pos -= delta_position * penetration * CONST_K_ROBOT_WITH_ROBOT;
        robot_b.pos += delta_position * penetration * CONST_K_ROBOT_WITH_ROBOT;
        double delta_velocity = (robot_b.velocity - robot_a.velocity) * delta_position
                                - robot_a.radius_change_speed - robot_b.radius_change_speed;
        if (delta_velocity < 0) {
            delta_position *= delta_velocity * hit_e_plus_1;
            robot_a.velocity += delta_position * CONST_K_ROBOT_WITH_ROBOT;
            robot_b.velocity -= delta_position * CONST_K_ROBOT_WITH_ROBOT;
        }
        return true;
    }

    return false;
}

inline void Simulation::collide_ball_with_arena(BallUnit &ball) {
    auto dan = arena.dan_to_arena(ball.pos);
    if (dan.first < CONST_BALL_RADIUS - 1e-12) {
        double penetration = CONST_BALL_RADIUS - dan.first;
        double velocity = ball.velocity * dan.second;
        ball.pos += penetration * dan.second;
        if (velocity < 0) {
            ball.velocity -= CONST_BALL_ARENA_E_PLUS_1 * velocity * dan.second;
        }
//        counter ++;
    }
}

inline void Simulation::collide_robot_with_arena(RobotUnit &robot) {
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

inline void Simulation::simulate_ball(BallUnit &ball) {
    ball.move(CONST_TICK_DT);
    collide_ball_with_arena(ball);
}

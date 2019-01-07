#include "Simulation.h"

#include "Constants.h"

void update(double dt) {
//    shuffle(robots)
//    for robot in robots:
//    if robot.touch:
//    let target_velocity = clamp(
//            robot.action.target_velocity,
//            ROBOT_MAX_GROUND_SPEED)
//    target_velocity -= robot.touch_normal
//                       * dot(robot.touch_normal, target_velocity)
//    let target_velocity_change = target_velocity - robot.velocity
//    if length(target_velocity_change) > 0:
//    let acceleration = ROBOT_ACCELERATION * max(0, robot.touch_normal.y)
//    robot.velocity += clamp(
//            normalize(target_velocity_change) * acceleration * delta_time,
//            length(target_velocity_change))
//    if robot.action.use_nitro:
//    let target_velocity_change = clamp(
//            robot.action.target_velocity - robot.velocity,
//            robot.nitro * NITRO_POINT_VELOCITY_CHANGE)
//    if length(target_velocity_change) > 0:
//    let acceleration = normalize(target_velocity_change)
//                       * ROBOT_NITRO_ACCELERATION
//    let velocity_change = clamp(
//            acceleration * delta_time,
//            length(target_velocity_change))
//    robot.velocity += velocity_change
//    robot.nitro -= length(velocity_change)
//                   / NITRO_POINT_VELOCITY_CHANGE
//    move(robot)
//    robot.radius = ROBOT_MIN_RADIUS + (ROBOT_MAX_RADIUS - ROBOT_MIN_RADIUS)
//                                      * robot.action.jump_speed / ROBOT_MAX_JUMP_SPEED
//    robot.radius_change_speed = robot.action.jump_speed
//    move(ball)
//    for i in 0 .. length(robots) - 1:
//    for j in 0 .. i - 1:
//    collide_entities(robots[i], robots[j])
//    for robot in robots:
//    collide_entities(robot, ball)
//    collision_normal = collide_with_arena(robot)
//    if collision_normal is None:
//    robot.touch = false
//    else:
//    robot.touch = true
//    robot.touch_normal = collision_normal
//    collide_with_arena(ball)
//    if abs(ball.position.z) > arena.depth / 2 + ball.radius:
//    goal_scored()
//    10
//    for robot in robots:
//    if robot.nitro == MAX_NITRO_AMOUNT:
//    continue
//    for pack in nitro_packs:
//    if not pack.alive:
//    continue
//    if length(robot.position - pack.position) <= robot.radius + pack.radius:
//    robot.nitro = MAX_NITRO_AMOUNT
//    pack.alive = false
//    pack.respawn_ticks = NITRO_PACK_RESPAWN_TICKS

}

//double tick_dt = 1.0 / TICKS_PER_SECOND;
//double microtick_dt = tick_dt / MICROTICKS_PER_TICK;
//
//inline void Simulation::simulate_ball(BallUnit &ball, int ticks) {
//
//
//
//    for (int k = 0; k < ticks; k++) {
////        // TODO: add check for players.
////        auto dan = arena.dan_to_arena(ball.pos);
////
////        if (dan.first <= BALL_RADIUS + ball.velocity.length() * tick_dt) {
//            for (int i = 0; i < MICROTICKS_PER_TICK; i++) {
////                ball.move(microtick_dt);
//
//                ball.velocity.clamp(MAX_ENTITY_SPEED);
//                ball.pos += ball.velocity * microtick_dt;
//                ball.pos.y -= GRAVITY * microtick_dt * microtick_dt / 2.0;
//                ball.velocity.y -= GRAVITY * microtick_dt;
//
////                collide_ball_with_arena(ball);
//
//                auto dan = arena.dan_to_arena(ball.pos);
//                if (dan.first < BALL_RADIUS) {
//                    double penetration = BALL_RADIUS - dan.first;
//                    double velocity = ball.velocity * dan.second;
//                    ball.pos += penetration * dan.second;
//                    if (velocity < 0) {
//                        ball.velocity -= (1.0 + BALL_ARENA_E) * dan.second * velocity;
//                    }
//                }
//            }
////        } else {
//////            ball.move(tick_dt);
////
////            ball.velocity.clamp(MAX_ENTITY_SPEED);
////                ball.pos += ball.velocity * tick_dt;
////                ball.pos.y -= GRAVITY * microtick_dt * tick_dt / 2.0;
////                ball.velocity.y -= GRAVITY * tick_dt;
////        }
//    }
//}



//void Simulation::collide_robot_with_arena(RobotUnit &robot) {
//    auto dan = arena.dan_to_arena(robot.pos);
//    if (dan.first < robot.radius) {
//        double velocity = robot.velocity * dan.second - robot.radius_change_speed;
//
//        robot.pos += (robot.radius - dan.first) * dan.second;
//        if (velocity < 0) {
//            robot.velocity -= (1.0 + ROBOT_ARENA_E) * dan.second * velocity;
//        }
//        robot.touch = true;
//        robot.touch_normal = dan.second;
//    }
//
//    robot.touch = false;
//}

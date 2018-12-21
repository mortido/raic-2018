#pragma once

#include "Units.h"
#include "ArenaHelper.h"
class Simulation {
public:
    ArenaHelper arena;
    void collide_ball_with_arena(BallUnit& ball);
    void collide_robot_with_arena(RobotUnit& robot);

    void collide_ball_with_robot(BallUnit& ball, RobotUnit& robot);
    void collide_robot_with_robot(RobotUnit& a, RobotUnit& b);

    void simulate_ball(BallUnit &ball, int ticks);
};

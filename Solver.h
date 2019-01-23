#pragma once

#include <memory>

#include "model/Robot.h"
#include "model/Action.h"
#include "model/Game.h"
#include <vector>
#include "Node.h"
#include "Constants.h"
#include <ctime>
#include "Simulation.h"

using namespace std;

class Solver {

public:
    bool is_teammate[6];
    Node roots[6];
    Node *current[6];

    int team_size, robots_count;

    vector<Vec3D> directions;
    Simulation simulation;
    vector<int> all_actions = {0, 1, 2, 3, 4};
    vector<int> fly_actions = {0, 1, 2, 3, 4};
    vector<int> presolve_actions = {0, 1, 2, 3, 4};

    void apply_move(const model::Robot &robot, model::Action &action);

    void apply_move(RobotUnit &robot, int action);

    void init(const model::Game &world);

    void reset();

    void solve(const model::Game &world);

    void backprop(Node *current, double score);

    void pre_solve(int iter, int presove_for, int action,
                   BallUnit ball, vector<RobotUnit> robots, Node *cur, int fork_at);

    double exploration_param = sqrt(2.0);
    int fork_at[5] = {40, 20, 50, 30, 10};

    int max_depth = 70;
//    int pre_solve_depth_1 = 25;
//    int pre_solve_depth_2 = 50;
    int max_sim_depth = 200;
    clock_t TL = static_cast<clock_t>(0.016 * CLOCKS_PER_SEC);

    BallUnit ball;
    vector<NitroPackUnit> nitros;
    vector<RobotUnit> robots;
    vector<int> temp_solution;

    double ttt = 0.0;
};

inline void Solver::apply_move(const model::Robot &robot, model::Action &action) {
    int best = roots[robot.id - 1].get_best_action();


    action.use_nitro = false;

    if (best == 4) {
        action.jump_speed = CONST_ROBOT_MAX_JUMP_SPEED;
        action.target_velocity_x = robot.velocity_x;
        action.target_velocity_y = robot.velocity_y;
        action.target_velocity_z = robot.velocity_z;

    } else {
        action.jump_speed = 0.0;

        Vec3D &tv = directions[best];
        action.target_velocity_x = tv.x;
        action.target_velocity_y = tv.y;
        action.target_velocity_z = tv.z;
    }

}

inline void Solver::apply_move(RobotUnit &robot, int action) {
    robot.use_nitro = false;

    if (action == 4) {
        robot.radius_change_speed = CONST_ROBOT_MAX_JUMP_SPEED;
        robot.target_velocity = robot.velocity;

    } else {
        robot.radius_change_speed = 0.0;
        robot.target_velocity = directions[action];
    }
}

inline void Solver::init(const model::Game &world) {
    temp_solution.reserve(static_cast<unsigned long long int>(max_depth * 2));
    robots_count = static_cast<int>(world.robots.size());
    team_size = robots_count / 2;

    for (int i = 0; i < robots_count; i++) {
        robots.emplace_back(RobotUnit());
    }

    directions.emplace_back(Vec3D(CONST_ROBOT_MAX_GROUND_SPEED, 0.0, 0.0));
    directions.emplace_back(Vec3D(-CONST_ROBOT_MAX_GROUND_SPEED, 0.0, 0.0));
    directions.emplace_back(Vec3D(0.0, 0.0, CONST_ROBOT_MAX_GROUND_SPEED));
    directions.emplace_back(Vec3D(0.0, 0.0, -CONST_ROBOT_MAX_GROUND_SPEED));

    // J
    directions.emplace_back(Vec3D(0.0, 0.0, 0.0)); // same speed...


//    if (!world.nitro_packs.empty()) {
//
//        // J + N
//        directions.emplace_back(Vec3D(MAX_ENTITY_SPEED, 0.0, 0.0));
//        directions.emplace_back(Vec3D(-MAX_ENTITY_SPEED, 0.0, 0.0));
//        directions.emplace_back(Vec3D(0.0, 0.0, MAX_ENTITY_SPEED));
//        directions.emplace_back(Vec3D(0.0, 0.0, -MAX_ENTITY_SPEED));
//        directions.emplace_back(Vec3D(0.0, MAX_ENTITY_SPEED, 0.0));
//
//        // J + N (!touch)
//        directions.emplace_back(Vec3D(0.0, -MAX_ENTITY_SPEED, 0.0));
//
//        // N (!touch)
//        directions.emplace_back(Vec3D(MAX_ENTITY_SPEED, 0.0, 0.0));
//        directions.emplace_back(Vec3D(-MAX_ENTITY_SPEED, 0.0, 0.0));
//        directions.emplace_back(Vec3D(0.0, 0.0, MAX_ENTITY_SPEED));
//        directions.emplace_back(Vec3D(0.0, 0.0, -MAX_ENTITY_SPEED));
//        directions.emplace_back(Vec3D(0.0, MAX_ENTITY_SPEED, 0.0));
//        directions.emplace_back(Vec3D(0.0, -MAX_ENTITY_SPEED, 0.0));
//    }
}

inline void Solver::solve(const model::Game &world) {
    clock_t begin = clock();

    ball.update(world.ball);
    for (const auto &r:world.robots) {
        robots[r.id - 1].update(r);
    }

    // These policy should give some raw representation about moves in different directions.
    for (int i = 0; i < robots_count; i++) {
//        bool prev_best = roots[i].populate_best_solution(temp_solution);

        roots[i].reset();
//        Node* cur = &roots[i];

//        if (prev_best) {
//            int goal = 0;
//            for(int action:temp_solution){
//                cur = cur->create_children(action);
//                apply_move(robots[i], action);
//                simulation.simulate_tick(robots, ball);
//
//                if (fabs(ball.pos.z) > 42.0) {
//                    goal = ball.pos.z > 0 ? 1 : -1;
//                }
//            }
//
////            if (!goal) {
////                for (int i = 0; i < max_sim_depth; i++) {
////                    simulation.simulate_ball(ball);
////                    if (fabs(ball.pos.z) > 42.0) {
////                        goal = ball.pos.z > 0 ? 1 : -1;
////                        break;
////                    }
////                }
////            }
//
//            // TODO: EEEEEVAAAAAAAAAL
//
//            ball.update(world.ball);
//            for (const auto &r:world.robots) {
//                robots[r.id - 1].update(r);
//            }
//        }

        for (int a:all_actions) {
            pre_solve(0, i, a, ball, robots, &roots[i], fork_at[world.current_tick % 5]);
        }
    }

    ttt += (double) (clock() - begin) / CLOCKS_PER_SEC;
    cout << ttt / (world.current_tick + 1) << endl;
    int Y = 0;

    // TODO: solve all simultaneous.



//    int k = 0;
//    while ((clock() - begin) < TL) {
//        int goal = 0;
//
//        for (int i = 0; i < robots_count; i++) {
//            current[i] = &roots[i];
//        }
//
//        for (int i = 0; i < max_depth; i++) {
//            for (int j = 0; j < robots_count; j++) {
//                current[j] = current[j]->select(exploration_param);
//                // TODO: add branching.
//                // TODO: apply move. robots[j]
//            }
//
//            simulation.simulate_tick(robots, ball);
//
//            if (fabs(ball.pos.z) > 42.0) {
//                goal = ball.pos.z > 0 ? 1 : -1;
//                break;
//            }
//        }
//
//        if (!goal) {
//            for (int i = 0; i < max_sim_depth; i++) {
//                simulation.simulate_ball(ball);
//                if (fabs(ball.pos.z) > 42.0) {
//                    goal = ball.pos.z > 0 ? 1 : -1;
//                    break;
//                }
//            }
//        }
//
//        double score = 0.5 + goal * 0.5;
//        k++;
//
//        for (int i = 0; i < robots_count; i++) {
//            backprop(current[i], is_teammate[i] ? score : 1.0 - score);
//        }
//    }
}

inline void Solver::backprop(Node *current, double score) {
    while (current) {
        current->score += score;
        current->visits++;
        current = current->parent;
    }
}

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
#include "pcg_random.hpp"
#include <random>

using namespace std;

class Solver {

public:
    pcg32 rng;
    std::uniform_int_distribution<int> mcts_actions_selector;
    std::poisson_distribution<int> mcts_fork_selector;

    bool is_teammate[6];
    Node *current[6];
    Node ROOTS[6];
    int mcts_fork_at[6];
    int prev_action[6];

    Node *NODE_POOL;
    int POOL_INDEX;

    const double EXPLORATION_PARAM = sqrt(2.0);
    const int FORK_AT[5] = {40, 20, 50, 30, 10};
    const int CALC_DEPTH = 70;
    const int BALL_SIM_DEPTH = 200;

    const double time_dilation = 1.0 - 1.0 / 135.0;
    double rest_ball_time_coef[270];
    double rest_robot_time_coef[270];
    double time_coefs[270];

    const clock_t TL = static_cast<clock_t>(0.016 * CLOCKS_PER_SEC);

    int team_size, robots_count;
    vector<Vec3D> directions;
    Simulation simulation;

    /* ACTIONS
     * 0 - right
     * 1 - left
     * 2 - forward (to enemy gates)
     * 3 - backward
     * 4 - jump (with same speed)
     * 5 - same speed
     * 6 - go to ball
     * 7 - go to gates
     */
    vector<int> all_actions = {0, 1, 2, 3, 4};
    vector<int> mcts_actions = {0, 1, 2, 3, 4};
    vector<int> pre_solve_actions = {0, 1, 2, 3, 4};

    BallUnit ball;
    vector<NitroPackUnit> nitros;
    vector<RobotUnit> robots;

    vector<vector<int>> best_solutions;

    double SUM_TIME_SPENT = 0.0;
    double SUM_K = 0.0;


    void apply_move(const model::Robot &robot, model::Action &action);

    void apply_move(RobotUnit &robot, int action);

    void init(const model::Game &world);

    void reset();

    void solve(const model::Game &world);

    void backprop(Node *current, double score);

    void pre_solve(int iter, int presove_for, int action,
                   BallUnit ball, vector<RobotUnit> robots, Node *cur, int fork_at);

    Solver();

    ~Solver();
};

inline void Solver::init(const model::Game &world) {

    double td = 1.0;
    for (int i = 0; i < CALC_DEPTH + BALL_SIM_DEPTH; i++) {
        rest_ball_time_coef[i] = 0.0;
        rest_robot_time_coef[i] = 0.0;
        time_coefs[i] = td;
        for (int j = 0; j <= i; j++) {
            rest_ball_time_coef[j] += td;
            if (i < CALC_DEPTH) {
                rest_robot_time_coef[j] += td;
            }
        }
        td *= time_dilation;
    }

    robots_count = static_cast<int>(world.robots.size());
    team_size = robots_count / 2;

    for (int i = 0; i < robots_count; i++) {
        robots.emplace_back(RobotUnit());
        best_solutions.emplace_back(vector<int>(CALC_DEPTH, 0));
        is_teammate[i] = world.robots[i].is_teammate;
    }

    directions.emplace_back(Vec3D(CONST_ROBOT_MAX_GROUND_SPEED, 0.0, 0.0));
    directions.emplace_back(Vec3D(-CONST_ROBOT_MAX_GROUND_SPEED, 0.0, 0.0));
    directions.emplace_back(Vec3D(0.0, 0.0, CONST_ROBOT_MAX_GROUND_SPEED));
    directions.emplace_back(Vec3D(0.0, 0.0, -CONST_ROBOT_MAX_GROUND_SPEED));

    // J
    directions.emplace_back(Vec3D(0.0, 0.0, 0.0)); // same speed...
    directions.emplace_back(Vec3D(0.0, 0.0, 0.0)); // same speed...

    directions.emplace_back(Vec3D(CONST_ROBOT_MAX_GROUND_SPEED, 0.0, CONST_ROBOT_MAX_GROUND_SPEED));
    directions.emplace_back(Vec3D(CONST_ROBOT_MAX_GROUND_SPEED, 0.0, -CONST_ROBOT_MAX_GROUND_SPEED));
    directions.emplace_back(Vec3D(-CONST_ROBOT_MAX_GROUND_SPEED, 0.0, CONST_ROBOT_MAX_GROUND_SPEED));
    directions.emplace_back(Vec3D(-CONST_ROBOT_MAX_GROUND_SPEED, 0.0, -CONST_ROBOT_MAX_GROUND_SPEED));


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

inline void Solver::apply_move(const model::Robot &robot, model::Action &action) {
    int best = ROOTS[robot.id - 1].get_best_action();

    if (best < 0) {
        return;
    }

    action.use_nitro = false;

    if (best == 4) {
        action.jump_speed = CONST_ROBOT_MAX_JUMP_SPEED;
        action.target_velocity_x = robot.velocity_x;
        action.target_velocity_y = robot.velocity_y;
        action.target_velocity_z = robot.velocity_z;

    } else if (best == 5) {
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

    } else if (action == 5) {
        robot.target_velocity = robot.velocity;
    } else {
        robot.radius_change_speed = 0.0;
        robot.target_velocity = directions[action];
    }
}

inline void Solver::solve(const model::Game &world) {
    clock_t begin = clock();

    POOL_INDEX = 0;

    ball.update(world.ball);
    for (const auto &r:world.robots) {
        robots[r.id - 1].update(r);
    }

    for (int i = 0; i < robots_count; i++) {
        if (!ROOTS[i].populate_best_solution(best_solutions[i])) {
            // TODO: default policy (all goes to ball, one to gates).
            // Do nothing for now.
            for (int t = 0; t < CALC_DEPTH; t++) {
                best_solutions[i][t] = 5;
            }
        }
        ROOTS[i].reset();
    }

    for (int i = 0; i < robots_count; i++) {
        current[i] = &ROOTS[i];
        for (int action:best_solutions[i]) {
            // Now current nodes points to the end of "prev_best", so we can easily backprop from it.
            current[i] = current[i]->create_children(action, NODE_POOL + (POOL_INDEX++));
        }
    }

    // These policy should give some raw representation about moves in different directions.
    for (int i = 0; i < robots_count; i++) {
        for (int a:all_actions) {
            pre_solve(0, i, a, ball, robots, &ROOTS[i], FORK_AT[world.current_tick % 5]);
        }
    }

    SUM_TIME_SPENT += (double) (clock() - begin) / CLOCKS_PER_SEC;


////     MCTS part
//    int k = 0;
//    int action = 0;
//    while ((clock() - begin) < TL || k < 1500) {
//        int goal = 0;
//        int fork_counter = mcts_fork_selector(rng);
//
//        for (int i = 0; i < robots_count; i++) {
//            current[i] = &ROOTS[i];
////            mcts_fork_at[i] = mcts_fork_selector(rng);
//        }
//
//        for (int i = 0; i < CALC_DEPTH; i++) {
//            if (fork_counter > 0) {
//                fork_counter--;
//                for (int j = 0; j < robots_count; j++) {
//                    action = current[j]->select_ucb(EXPLORATION_PARAM);
//                    if (action < 0) {
//                        action = prev_action[j];
//                    } else {
//                        prev_action[j] = action;
//                    }
//                    current[j] = current[j]->create_children(action, NODE_POOL + (POOL_INDEX++));
//                    apply_move(robots[j], action);
//                }
//            } else {
//                fork_counter = mcts_fork_selector(rng);
//                for (int j = 0; j < robots_count; j++) {
//                    if(mcts_actions.size()==current[j]->children.size()){
//                        action = current[j]->select_ucb(EXPLORATION_PARAM);
//                    }else{
//                        action = mcts_actions[mcts_actions_selector(rng)];
//                    }
//
//                    prev_action[j] = action;
//                    current[j] = current[j]->create_children(action, NODE_POOL + (POOL_INDEX++));
//                    apply_move(robots[j], action);
//                }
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
//            for (int i = 0; i < BALL_SIM_DEPTH; i++) {
//                simulation.simulate_ball(ball);
//                if (fabs(ball.pos.z) > 42.0) {
//                    goal = ball.pos.z > 0 ? 1 : -1;
//                    break;
//                }
//            }
//        }
//
//        double score = 0.5 + goal * 0.5;
//
//
//        for (int i = 0; i < robots_count; i++) {
//            backprop(current[i], is_teammate[i] ? score : 1.0 - score);
////            backprop(current[i], score);
//        }
//
//        k++;
//        SUM_K += 1.0;
//    }

    cout << SUM_TIME_SPENT / (world.current_tick + 1) << " " << SUM_K / (world.current_tick + 1) << endl;
}

inline void Solver::backprop(Node *current, double score) {
    int upd_from_child = 0;
    while (current) {
//        if(current->score>0){
//            score = max(score, current->score/current->visits);
//        }
        current->score += score;
        current->visits++;

        // Just in case if some node was previously evaluated as leaf (goal occurred).
        current->child_visits_sum += upd_from_child;


        upd_from_child = 1;
        current = current->parent;
    }
}

inline void Solver::reset() {
    for (int i = 0; i < robots_count; i++) {
        ROOTS[i].reset();
    }
}

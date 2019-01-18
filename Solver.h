#pragma once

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
    int team_size, robots_count;

    vector<Vec3D> directions;
    Simulation simulation;

    void apply_move(const model::Robot &robot, model::Action &action);

    void init(const model::Game &world);

    void solve(const model::Game &world);

    void backprop(Node *current, double score);


    double exploration_param = sqrt(2.0);
    int depth = 100;
    int max_sim_depth = 200;
    clock_t TL = static_cast<clock_t>(0.016 * CLOCKS_PER_SEC);
};

inline void Solver::apply_move(const model::Robot &robot, model::Action &action) {
    Node *best = roots[robot.id - 1].select_best();
    best->apply_move(action);
}

inline void Solver::init(const model::Game &world) {
    robots_count = static_cast<int>(world.robots.size());
    team_size = robots_count / 2;

    directions.emplace_back(Vec3D(ROBOT_MAX_GROUND_SPEED, 0.0, 0.0));
    directions.emplace_back(Vec3D(-ROBOT_MAX_GROUND_SPEED, 0.0, 0.0));
    directions.emplace_back(Vec3D(0.0, 0.0, ROBOT_MAX_GROUND_SPEED));
    directions.emplace_back(Vec3D(0.0, 0.0, -ROBOT_MAX_GROUND_SPEED));

    // J
    directions.emplace_back(Vec3D(0.0, 0.0, 0.0)); // TODO: same speed...

    // J + N
    directions.emplace_back(Vec3D(MAX_ENTITY_SPEED, 0.0, 0.0));
    directions.emplace_back(Vec3D(-MAX_ENTITY_SPEED, 0.0, 0.0));
    directions.emplace_back(Vec3D(0.0, 0.0, MAX_ENTITY_SPEED));
    directions.emplace_back(Vec3D(0.0, 0.0, -MAX_ENTITY_SPEED));
    directions.emplace_back(Vec3D(0.0, MAX_ENTITY_SPEED, 0.0));

    // J + N (!touch)
    directions.emplace_back(Vec3D(MAX_ENTITY_SPEED, 0.0, 0.0));
    directions.emplace_back(Vec3D(-MAX_ENTITY_SPEED, 0.0, 0.0));
    directions.emplace_back(Vec3D(0.0, 0.0, MAX_ENTITY_SPEED));
    directions.emplace_back(Vec3D(0.0, 0.0, -MAX_ENTITY_SPEED));
    directions.emplace_back(Vec3D(0.0, MAX_ENTITY_SPEED, 0.0));
    directions.emplace_back(Vec3D(0.0, -MAX_ENTITY_SPEED, 0.0));

    // N (!touch)
    directions.emplace_back(Vec3D(MAX_ENTITY_SPEED, 0.0, 0.0));
    directions.emplace_back(Vec3D(-MAX_ENTITY_SPEED, 0.0, 0.0));
    directions.emplace_back(Vec3D(0.0, 0.0, MAX_ENTITY_SPEED));
    directions.emplace_back(Vec3D(0.0, 0.0, -MAX_ENTITY_SPEED));
    directions.emplace_back(Vec3D(0.0, MAX_ENTITY_SPEED, 0.0));
    directions.emplace_back(Vec3D(0.0, -MAX_ENTITY_SPEED, 0.0));
}

inline void pre_solve(){

}

inline void Solver::solve(const model::Game &world) {
    clock_t begin = clock();

    // TODO: default policy with branching - calc every robot separately while all others are staying still... or do nothing...
    // These policy should give some raw representation about moves in different directions.
    pre_solve();



    // TODO: solve all simultaneous.

    BallUnit ball;

    int k = 0;
    while ((clock() - begin) < TL) {
        int goal = 0;
        for (int i = 0; i < depth; i++) {

            if (abs(ball.pos.z) > 42.0) {
                goal = ball.pos.z > 0 ? 1 : -1;
                break;
            }
        }

        if (!goal) {
            for (int i = 0; i < max_sim_depth; i++) {
                simulation.simulate_ball(ball);
                if (abs(ball.pos.z) > 42.0) {
                    goal = ball.pos.z > 0 ? 1 : -1;
                    break;
                }
            }
        }

        double score = 0.5 + goal * 0.5;
        k++;
    }
}

inline void Solver::backprop(Node *current, double score) {
    while (current) {
        current->score += score;
        current = current->parent;
    }
}

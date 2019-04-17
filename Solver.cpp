#include "Solver.h"

void
Solver::pre_solve(int iter, int presove_for, int action, BallUnit ball, vector<RobotUnit> robots, Node *cur,
                  int fork_at) {

    while (true) {
        int goal = 0;
        cur = cur->create_children(action, NODE_POOL + (POOL_INDEX++));

        for (int i = 0; i < robots_count; i++) {
            if (i != presove_for) {
                apply_move(robots[i], best_solutions[i][iter]);
            }else{
                apply_move(robots[i], action);
            }
        }

        simulation.simulate_tick(robots, ball);

        if (fabs(ball.pos.z) > 42.0) {
            goal = ball.pos.z > 0 ? 1 : -1;
        }

//        Vec3D

        double player_scores[2]={0.0, 0.0};

        for (int i = 0; i < robots_count; i++) {
            // TODO: evaluate current positions.
        }

        iter++;
        if (iter == fork_at) {
            for (int a:pre_solve_actions) {
                pre_solve(iter, presove_for, a, ball, robots, cur, 0);
            }
            return;
        } else if(iter >= CALC_DEPTH){
            for (int i = 0; i < BALL_SIM_DEPTH; i++) {
                simulation.simulate_ball(ball);

                // TODO: evaluate current BALL positions.
                iter++;

                if (fabs(ball.pos.z) > 42.0) {
                    goal = ball.pos.z > 0 ? 1 : -1;
                    break;
                }
            }

            for (int i = 0; i < robots_count; i++) {
                if (i != presove_for) {
                    backprop(current[i], is_teammate[i] ? score : 1.0 - score);
                } else {
                    backprop(cur, is_teammate[i] ? score : 1.0 - score);
                }
            }
            return;
        }
    }
}


Solver::Solver() : rng(2707) {
    mcts_actions_selector = std::uniform_int_distribution<int>(0, static_cast<int>(mcts_actions.size() - 1));
    mcts_fork_selector = std::poisson_distribution<int>(10);

    NODE_POOL = new Node[10000000];
}

Solver::~Solver() {
    delete NODE_POOL;
}


#include "Solver.h"

void
Solver::pre_solve(int iter, int presove_for, int action, BallUnit ball, vector<RobotUnit> robots, Node *cur, int fork_at) {

    while (true) {
        int goal = 0;
        cur = cur->create_children(action);

        apply_move(robots[presove_for], action);
        simulation.simulate_tick(robots, ball);

        if (fabs(ball.pos.z) > 42.0) {
            goal = ball.pos.z > 0 ? 1 : -1;
        }

        iter++;
        if (iter >= max_depth || goal) {

            double score = 0.0;

            if (!goal) {
                for (int i = 0; i < max_sim_depth; i++) {
                    simulation.simulate_ball(ball);
                    if (fabs(ball.pos.z) > 42.0) {
                        goal = ball.pos.z > 0 ? 1 : -1;
                        break;
                    }
                }

//                if (!goal) {
//                    double min_d = (robots[presove_for].pos - ball.pos).sq_length();
//
//                    if (is_teammate[presove_for] && presove_for % team_size == 0) {
//                        min_d = min(min_d,
//                                    robots[presove_for].pos.x * robots[presove_for].pos.x
//                                    + (robots[presove_for].pos.z - 40) * (robots[presove_for].pos.z - 40));
//                    }
//
//                    score = 0.5 - min_d / 15000.0;
//                }


            } else {
                // TODO: check case for early goal.
            }

//            if (goal) {
            score = is_teammate[presove_for] ? (0.5 + 0.5 * goal) : (0.5 - 0.5 * goal);
//            }

            backprop(cur, score);
            break;

        } else if (iter == fork_at){// pre_solve_depth_1){// || iter == pre_solve_depth_2) {
            for (int a:presolve_actions) {
                pre_solve(iter, presove_for, a, ball, robots, cur, 0);
            }
            break;
        }
    }
}

inline void Solver::reset() {

}

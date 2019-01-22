#include "MyStrategy.h"

MyStrategy::MyStrategy() {}

void
MyStrategy::act(const model::Robot &me, const model::Rules &rules, const model::Game &game, model::Action &action) {

    if (last_tick == -1) {
        init(rules, game);
    }


    if (fabs(game.ball.z) > 42.0) {
        // TODO: Handle restart.
        cout << game.current_tick << " " << game.ball.z << endl;
        return;
    }

    if (last_tick != game.current_tick) {
//        move(game);
        solver.solve(game);
    }
    last_tick = game.current_tick;

//    if (me.id == 1) {
//        action.target_velocity_x = game.ball.x - me.x;
//        action.target_velocity_y = game.ball.y - me.y;
//        action.target_velocity_z = game.ball.z - me.z;
//    }

    solver.apply_move(me, action);
}

void MyStrategy::init(const model::Rules &rules, const model::Game &world) {
//    for (int i = 0; i < world.robots.size(); i++) {
//        robots.emplace_back(RobotUnit());
//    }
//
//    for (int i = 0; i < world.nitro_packs.size(); i++) {
//        nitros.emplace_back(NitroPackUnit());
//    }
    solver.init(world);
}

#include <iostream>
#include <ctime>

void MyStrategy::move(const model::Game &world) {

//    int t=100;
//
//    if (world.current_tick && world.current_tick%t==0) {
//        cout << world.current_tick << endl;
//
//
////        if(world.current_tick==123){
////            int y=0;
////        }
////simulation.simulate_ball(ball, 1);
//        for (int i = 0; i < t; i++) {
//            for (int i = 0; i < 1; i++) {
//                robots[i].target_velocity = ball.pos - robots[i].pos;
//            }
//            simulation.simulate_tick(robots, ball, nitros);
//        }
//    }
//
//        if (world.current_tick > 2000) {
//            exit(0);
//        }
//
//    if ( world.current_tick%t==0 && abs(world.ball.z)<42.0) {
//        ball.update_and_compare(world.ball);
//        for (const auto &r:world.robots) {
//            robots[r.id - 1].update_and_compare(r);
//        }
//    }
////    for (const auto &n:world.nitro_packs) {
////        nitros[n.id - 1].update(n);
////    }





















//    clock_t begin = clock();
//    int i = 0;
//    while ((clock() - begin) < 0.02 * CLOCKS_PER_SEC) {
//
//        for (auto &robot:robots) {
//            robot.target_velocity = ball.pos - robot.pos;
//
//            break;
//        }
////        if (i % 200 == 0) {
////            ball.update(world.ball);
////        }
////        simulation.simulate_ball(ball);
//        simulation.simulate_tick(robots, ball, nitros);
//        i++;
//    }
//    min_s = min(min_s, i);
//    max_s = max(max_s, i);
//    all_sim += i;
//
//    cout << i << "  " << min_s << "  " << max_s << "  " << all_sim / (world.current_tick + 1) << endl;
//
//    ball.update(world.ball);
//    for (const auto &r:world.robots) {
//        robots[r.id - 1].update(r);
//    }
//
//    for (const auto &n:world.nitro_packs) {
//        nitros[n.id - 1].update(n);
//    }
//
//
//
//
//
//
//    // TODO: ///////////////////////////////////////////
//
//    ball.update(world.ball);
//    for (const auto &r:world.robots) {
//        robots[r.id - 1].update(r);
//    }
//
//    for (const auto &n:world.nitro_packs) {
//        nitros[n.id - 1].update(n);
//    }
//
//    // TODO: run solver for time limit



}




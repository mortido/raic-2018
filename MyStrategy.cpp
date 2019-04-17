#include "MyStrategy.h"

MyStrategy::MyStrategy() {}

void
MyStrategy::act(const model::Robot &me, const model::Rules &rules, const model::Game &game, model::Action &action) {

    if (last_tick == -1) {
        init(rules, game);
    }


    if (last_tick != game.current_tick) {
//        move(game);

        if (fabs(game.ball.z) > 42.0) {
            // TODO: Handle restart.
//            cout << game.current_tick << " " << game.ball.z << endl;
            cout << "==============================================================================================="
                 << game.players[0].score << " : " << game.players[1].score << endl;
            solver.reset();
        } else {
            solver.solve(game);

#ifdef LOCAL_RUN
            solver.ball.update(game.ball);
            for (const auto &r:game.robots) {
                solver.robots[r.id - 1].update(r);
            }
#endif
        }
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

#ifdef LOCAL_RUN

#include "rapidjson/writer.h"

inline void drawToBuffer(rapidjson::Writer<rapidjson::StringBuffer> &writer,
                         const Vec3D &position,
                         const double &radius,
                         double a = 0.5,
                         double r = 127,
                         double g = 127,
                         double b = 127) {

    writer.StartObject();
    writer.Key("Sphere");
    writer.StartObject();
    writer.Key("x");
    writer.Double(position.x);
    writer.Key("y");
    writer.Double(position.y);
    writer.Key("z");
    writer.Double(position.z);
    writer.Key("radius");
    writer.Double(radius);
    writer.Key("r");
    writer.Double(r);
    writer.Key("g");
    writer.Double(g);
    writer.Key("b");
    writer.Double(b);
    writer.Key("a");
    writer.Double(a);
    writer.EndObject();
    writer.EndObject();

}

#endif

string MyStrategy::custom_rendering() {
#ifdef LOCAL_RUN
    rapidjson::StringBuffer buf;
    rapidjson::Writer<rapidjson::StringBuffer> writer(buf);

    writer.StartArray();
    for (int r = 0; r < solver.robots_count; r++) {
        solver.current[r] = &solver.ROOTS[r];
    }
    for (int i = 0; i < solver.CALC_DEPTH; i++) {
        int action = -1;
        for (int r = 0; r < solver.robots_count; r++) {
            action = solver.current[r]->get_best_action();
            if (action < 0) {
                break;
            }

            solver.current[r] = solver.current[r]->children[action];

            solver.apply_move(solver.robots[r], action);
        }

        if (action < 0) {
            // TODO: break in case of no action...
            break;
        }

        solver.simulation.simulate_tick(solver.robots, solver.ball);
        for (int r = 0; r < solver.robots_count; r++) {
            if (solver.is_teammate[r]) {
                drawToBuffer(writer, solver.robots[r].pos, CONST_BALL_RADIUS, 0.5, 0, 255, 0);
            } else {
                drawToBuffer(writer, solver.robots[r].pos, CONST_BALL_RADIUS, 0.5, 0, 0, 255);
            }
        }

        drawToBuffer(writer, solver.ball.pos, CONST_BALL_RADIUS, 0.5, 255, 0, 0);
    }

    writer.EndArray();

    return buf.GetString();
#else
    return Strategy::custom_rendering();
#endif
}




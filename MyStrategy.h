#if defined(_MSC_VER) && (_MSC_VER >= 1200)
#pragma once
#endif

#ifndef _MY_STRATEGY_H_
#define _MY_STRATEGY_H_

#include "Strategy.h"
#include "Units.h"
#include <vector>
#include "Simulation.h"
//#include "SimulationPrecise.h"
#include "Solver.h"

using namespace std;

class MyStrategy : public Strategy {
public:
    int last_tick{-1};

//    BallUnit ball;
//    vector<NitroPackUnit> nitros;
//    vector<RobotUnit> robots;
//
//    double all_sim{0};
//    int min_s = 9999999;
//    int max_s = 0;
//
//    Simulation simulation;
//    SimulationPrecise simulation_precise;
    Solver solver;

    MyStrategy();

    void
    act(const model::Robot &me, const model::Rules &rules, const model::Game &game, model::Action &action) override;

    void init(const model::Rules &rules, const model::Game &world);

    void move(const model::Game &world);

    string custom_rendering() override;
};

#endif

#if defined(_MSC_VER) && (_MSC_VER >= 1200)
#pragma once
#endif

#ifndef _MY_STRATEGY_H_
#define _MY_STRATEGY_H_

#include "Strategy.h"
#include "Units.h"

class MyStrategy : public Strategy {
public:
    int last_tick{-1};

    BallUnit ball;

    MyStrategy();

    void act(const model::Robot& me, const model::Rules& rules, const model::Game&game, model::Action& action) override;
    void init (const model::Rules& rules, const model::Game& world);
    void move(const model::Game& world);
};

#endif

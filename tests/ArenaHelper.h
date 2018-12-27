#pragma once

#include <cassert>

#include "../ArenaHelper.h"
#include <random>
#include <iostream>
#include <ctime>

using namespace std;

void test_ArenaHelper() {
    ArenaHelper helper;

    std::uniform_real_distribution<double> rnd_x(0.0, helper.width/2.0);
    std::uniform_real_distribution<double> rnd_y(0.0, helper.height);
    std::uniform_real_distribution<double> rnd_z(0.0, helper.depth/2.0);
    std::default_random_engine re(42);
#ifdef DEBUG
    for (int i=0;i<10000000;i++){
        Vec3D point{rnd_x(re),rnd_y(re), rnd_z(re)};

        auto dan2 = helper.dan_to_arena_quarter_orig(point);

        auto dan1 = helper.dan_to_arena_quarter(point);

        assert (dan1.first==dan2.first);
        assert (dan1.second==dan2.second);

//        if(dan1.first!=dan2.first){
//            cout << i << " dist " << dan1.first << " " << dan2.first << endl;
//        }
//
//        if(dan1.second!=dan2.second){
//            cout << i << " normal " << endl;
//        }
    }
#endif
#ifndef DEBUG
    re = std::default_random_engine(41);
    clock_t begin = clock();

    for (int i=0;i<10000000;i++){
        Vec3D point{rnd_x(re),rnd_y(re), rnd_z(re)};
        auto dan2 = helper.dan_to_arena_quarter_orig(point);
    }

    clock_t end = clock();
    double elapsed_secs = double(end - begin) / CLOCKS_PER_SEC;

    cout << elapsed_secs << " s for original" << endl;

//    re = std::default_random_engine(41);
//    begin = clock();
//
//    for (int i=0;i<10000000;i++){
//        Vec3D point{rnd_x(re),rnd_y(re), rnd_z(re)};
//        auto dan2 = helper.dan_to_arena_quarter_3(point);
//    }
//
//    end = clock();
//    elapsed_secs = double(end - begin) / CLOCKS_PER_SEC;
//
//    cout << elapsed_secs << " s for my 3" << endl;


    re = std::default_random_engine(41);
    begin = clock();

    for (int i=0;i<10000000;i++){
        Vec3D point{rnd_x(re),rnd_y(re), rnd_z(re)};
        auto dan2 = helper.dan_to_arena_quarter_orig(point);
    }

    end = clock();
    elapsed_secs = double(end - begin) / CLOCKS_PER_SEC;

    cout << elapsed_secs << " s for original" << endl;

    re = std::default_random_engine(41);
    begin = clock();

    for (int i=0;i<10000000;i++){
        Vec3D point{rnd_x(re),rnd_y(re), rnd_z(re)};
        auto dan2 = helper.dan_to_arena_quarter(point);
    }

    end = clock();
    elapsed_secs = double(end - begin) / CLOCKS_PER_SEC;

    cout << elapsed_secs << " s for my" << endl;
#endif

}
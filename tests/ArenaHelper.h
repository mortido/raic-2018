#pragma once

#include <cassert>

#include "../ArenaHelper.h"
#include <random>
#include <iostream>
#include <ctime>
#include <fstream>

using namespace std;

void test_ArenaHelper() {
    ArenaHelper helper;

    std::uniform_real_distribution<double> rnd_x(0.0, helper.width / 2.0 + 3.0);
    std::uniform_real_distribution<double> rnd_y(-3.0, helper.height + 3.0);
    std::uniform_real_distribution<double> rnd_z(0.0, helper.depth / 2.0 + helper.goal_depth + 3.0);
    std::default_random_engine re(42);
#ifdef DEBUG
    for (int i = 0; i < 10000000000; i++) {

//        if (i==8256){
//            int y=0;
//        }

        Vec3D point{rnd_x(re), rnd_y(re), rnd_z(re)};

        auto dan2 = helper.dan_to_arena_quarter_orig(point);

        if (dan2.first < -0.167){
            continue;
        }

        auto dan1 = helper.dan_to_arena_quarter(point);

//        if (dan1.first != dan2.first) {
//            int y=0;
//        }
        assert (dan1.first == dan2.first);
        assert (dan1.second == dan2.second);

//        if(dan1.first!=dan2.first){
//            cout << i << " dist " << dan1.first << " " << dan2.first << endl;
//        }
//
//        if(dan1.second!=dan2.second){
//            cout << i << " normal " << endl;
//        }
    }

    cout << " ---" << endl;
#endif

#ifndef DEBUG
    re = std::default_random_engine(41);
    vector<Vec3D> points;
    for (int i=0;i<10000000;i++){
        Vec3D point{rnd_x(re),rnd_y(re), rnd_z(re)};
        points.push_back(point);
    }

//    std::ifstream file("../noteboooks/9m_positions.csv");
//    int id;
//    double x,y,z;
//    while (file >>  x >> y >> z)
//    {
//        Vec3D point{x, y, z};
//        points.push_back(point);
//    }
//    // Close the File
//    file.close();



    clock_t begin = clock();
    for (Vec3D& point: points){
        auto dan2 = helper.dan_to_arena_quarter_orig(point);
    }
    clock_t end = clock();
    double elapsed_secs = double(end - begin) / CLOCKS_PER_SEC;
    cout << elapsed_secs << " s for original dan_to_arena_quarter" << endl;



    begin = clock();
    for (Vec3D& point: points){
        auto dan2 = helper.dan_to_arena_quarter_orig(point);
    }
    end = clock();
    elapsed_secs = double(end - begin) / CLOCKS_PER_SEC;
    cout << elapsed_secs << " s for original dan_to_arena_quarter" << endl;



    begin = clock();
    for (Vec3D& point: points){
        auto dan2 = helper.dan_to_arena_quarter(point);
    }
    end = clock();
    elapsed_secs = double(end - begin) / CLOCKS_PER_SEC;
    cout << elapsed_secs << " s for my dan_to_arena_quarter" << endl;
    cout << endl;
#endif

}
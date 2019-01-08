#pragma once

#include "../Simulation.h"
#include <iostream>
#include <ctime>
#include <fstream>
#include <vector>

using namespace std;

void test_ball_movement_on_empty_arena() {

//#ifndef DEBUG
    Simulation simulation;
    auto ball = BallUnit();
    Vec3D pos_error{0.0, 0.0, 0.0};
    Vec3D vel_error{0.0, 0.0, 0.0};
    int count = 0;

    vector<Vec3D> positions;
    vector<Vec3D> velocities;
    vector<int> lasts;

//    std::ifstream file("../noteboooks/ball_position_on_empty_arena.csv");
    int last;
    double x, y, z, vx, vy, vz;

    if (FILE *fp = fopen("../noteboooks/ball_position_on_empty_arena.csv", "r")) {
        while (fscanf(fp, "%d,%lf,%lf,%lf,%lf,%lf,%lf", &last, &vx, &vy, &vz, &x, &y, &z) == 7) {
            Vec3D pos{x, y, z};
            Vec3D vel{vx, vy, vz};
            positions.push_back(pos);
            velocities.push_back(vel);
            lasts.push_back(last);
        }
        fclose(fp);
    }

//    while (file >> id >> vx >> vy >> vz >> x >> y >> z) {
//
//    }
//    // Close the File
//    file.close();

    clock_t begin = clock();

    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    int moves_to_check = 100;

    for (int i = 0; i < positions.size() - moves_to_check; i++) {
        bool can = true;

        for (int k = 0; k < moves_to_check; k++) {
            if (lasts[i + k]) {
                can = false;
                break;
            }
        }

        if (can) {
            ball.pos = positions[i];
            ball.velocity = velocities[i];

            simulation.simulate_ball(ball, moves_to_check);
            pos_error += (ball.pos - positions[i + moves_to_check]).abs();
            vel_error += (ball.velocity - velocities[i + moves_to_check]).abs();

//            auto o = positions[i + moves_to_check];
//            auto oo = velocities[i + moves_to_check];
//            if ((ball.pos - positions[i + moves_to_check]).abs().y > 0.000001) {
//                int y = 0;
//            }
            count++;
        }
    }

    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    clock_t end = clock();
    double elapsed_secs = double(end - begin) / CLOCKS_PER_SEC;
    cout << elapsed_secs << " s for " << count << " ball simulations (x" << moves_to_check << " ticks)" << endl;
    cout << "(" << pos_error.x << ", " << pos_error.y << ", " << pos_error.z << ") sum pos error" << endl;
    cout << "(" << vel_error.x << ", " << vel_error.y << ", " << vel_error.z << ") sum vel error" << endl;
//#endif
}
#pragma once

#include "../Simulation.h"
#include <iostream>
#include <ctime>

using namespace std;

void test_tricky_ball_movement() {

#ifdef DEBUG
    Simulation simulation;
    auto ball = BallUnit();

    ball.pos = Vec3D(-23.019338622046326748, 17.999962430128810809, -19.14657426491466552);
    ball.velocity = Vec3D(14.682921642666871165, 0.058461879134667917024, -1.4818202142470027205);
    simulation.simulate_ball(ball, 1);
    ball.pos -= Vec3D(-22.774622648706465355, 17.996454426285627193, -19.171271268485416073);
    ball.velocity -= Vec3D(14.682959226403681896, -0.46121522321528829469, -1.4818202142470027205);
    assert(equal(ball.pos, Vec3D::ZERO, 1e-10));
    assert(equal(ball.velocity, Vec3D::ZERO, 1e-10));

    ball.pos = Vec3D(16.329517921537998859, 16.195591242457055614, -36.845542433926816273);
    ball.velocity = Vec3D(-25.283203469330487678, 7.6680203103518476127, 6.3722070924858815744);
    simulation.simulate_ball(ball, 1);
    ball.pos-= Vec3D(15.908131197049071304, 16.319208932268558954, -36.739319891201859036);
    ball.velocity-= Vec3D(-25.283203469330487678, 7.1669386313658574039, 6.3734987090127770415);
    assert(equal(ball.pos, Vec3D::ZERO, 1e-10));
    assert(equal(ball.velocity, Vec3D::ZERO, 1e-10));

    ball.pos = Vec3D(-27.995519339371629286, 2.9054418436248079516, 6.1702947673222912073);
    ball.velocity = Vec3D(-0.57403220611490801684, 6.0725454135943017775, -12.125100730674212457);
    simulation.simulate_ball(ball, 1);
    ball.pos-=Vec3D(-27.999998915097581431, 3.0028025199069756646, 5.9682097551443806793);
    ball.velocity-=Vec3D(0.0021698048401537694749, 5.600275987957815893, -12.125100730674212457);

    assert(equal(ball.pos, Vec3D::ZERO, 1e-6));
    assert(equal(ball.velocity, Vec3D::ZERO, 2e-5));


//    ball.pos = Vec3D(-0.4605970083768085, 3.0281765263984717, -47.985578869358065);
//    ball.velocity = Vec3D(-0.17064868654683402, -15.76269062933989, -0.0);
//    simulation.simulate_ball(ball, 1);
//    ball.pos-=Vec3D(-0.46344115315259055, 2.7959248288344525, -47.978955220893049);
//    ball.velocity-=Vec3D(-0.17064868654683402, -3.0602479584954265, -0.0);
//
//    assert(equal(ball.pos, Vec3D::ZERO, 1e-6));
//    assert(equal(ball.velocity, Vec3D::ZERO, 2e-5));
#endif

#ifndef DEBUG
    Simulation simulation;
    auto ball = BallUnit();

    clock_t begin = clock();

    for (int i = 0; i < 80; i++) {
        ball.pos = Vec3D(-23.019338622046326748, 17.999962430128810809, -19.14657426491466552);
        ball.velocity = Vec3D(14.682921642666871165, 0.058461879134667917024, -1.4818202142470027205);
        simulation.simulate_ball(ball, 500);
    }

    for (int i = 0; i < 80; i++) {
        ball.pos = Vec3D(16.329517921537998859, 16.195591242457055614, -36.845542433926816273);
        ball.velocity = Vec3D(-25.283203469330487678, 7.6680203103518476127, 6.3722070924858815744);
        simulation.simulate_ball(ball, 500);
    }

    for (int i = 0; i < 40; i++) {
        ball.pos = Vec3D(-27.995519339371629286, 2.9054418436248079516, 6.1702947673222912073);
        ball.velocity = Vec3D(-0.57403220611490801684, 6.0725454135943017775, -12.125100730674212457);
        simulation.simulate_ball(ball, 500);
    }

    clock_t end = clock();
    double elapsed_secs = double(end - begin) / CLOCKS_PER_SEC;
    cout << elapsed_secs << " s for 100 000 ball simulations" << endl;

#endif
}
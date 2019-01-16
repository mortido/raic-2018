#include <cassert>
#include <cstdio>

#include "Vec3D.h"
#include "ArenaHelper.h"
#include "Simulator.h"
#include "Simulator_BallError.h"
#include "../Node.h"

int main() {
//    test_Vect3D();
    test_ArenaHelper();
    test_ball_movement_on_empty_arena();

    test_tricky_ball_movement();
}
#pragma once

#include <cassert>

#include "../Vec3D.h"

void test_Vect3D() {
#ifdef DEBUG
    Vec3D v1{1.0, 2.0, 3.0};

    assert (v1.x == 1.0);
    assert (v1.y == 2.0);
    assert (v1.z == 3.0);

    Vec3D v2{5.0, 6.0, 7.0};
    assert (v1 + v2 == Vec3D(6.0, 8.0, 10.0));
    assert (v1 - v2 == Vec3D(-4.0, -4.0, -4.0));

    assert (v1 == Vec3D(1.0, 2.0, 3.0));
    assert (v2 == Vec3D(5.0, 6.0, 7.0));

    v1 += v2;
    assert (v1 == Vec3D(6.0, 8.0, 10.0));
    assert (v2 == Vec3D(5.0, 6.0, 7.0));

    v1 -= v2;
    assert (v1 == Vec3D(1.0, 2.0, 3.0));
    assert (v2 == Vec3D(5.0, 6.0, 7.0));

    assert (v1 * 2.0 == Vec3D(2.0, 4.0, 6.0));
    assert (v1 == Vec3D(1.0, 2.0, 3.0));

    assert (v1 / 0.5 == Vec3D(2.0, 4.0, 6.0));
    assert (v1 == Vec3D(1.0, 2.0, 3.0));

    v1 *= 2.0;
    assert (v1 == Vec3D(2.0, 4.0, 6.0));
    v1 /= 2.0;
    assert (v1 == Vec3D(1.0, 2.0, 3.0));

    assert (v1 * v2 == 5.0 + 12.0 + 21.0);
    assert (v1 == Vec3D(1.0, 2.0, 3.0));
    assert (v2 == Vec3D(5.0, 6.0, 7.0));

    assert(equal(v1, Vec3D(1.0, 2.0, 3.0 + 1e-8), 1e-7));
    assert(!equal(v1, Vec3D(1.0, 2.0, 3.0 + 2e-7), 1e-7));

    assert(v1.sq_length() == 14.0);
    assert(sqrt(14.0) == v1.length());

    assert(unit(v1).length() == 1.0);
    assert(clamp(v1, 0.5).length() == 0.5);
    assert(clamp(v1, 1000.0).sq_length() == 14.0);
    assert (v1 == Vec3D(1.0, 2.0, 3.0));

    assert((Vec3D(6.0, 8.0, 10.0) * 1.0) == Vec3D(6.0, 8.0, 10.0));
    assert((Vec3D(6.0, 8.0, 10.0) * 100.0) == Vec3D(600.0, 800.0, 1000.0));
    assert((Vec3D(6.0, 8.0, 10.0) * 1.0) != Vec3D(600.0, 800.0, 1000.0));
    assert((Vec3D(6.0, 8.0, 10.0) * 100.0) != Vec3D(6.0, 8.0, 10.0));
    assert((Vec3D(6.0, 8.0, 10.0) * 1.0) != (Vec3D(6.0, 8.0, 10.0) * 100.0));

    assert(cos_between(Vec3D::X_UNIT * 1.0, Vec3D::Y_UNIT * 1.0) == 0.0);
    assert(cos_between(Vec3D::X_UNIT * 5.0, -1.5 * Vec3D::X_UNIT) == -1.0);

    v1.clamp(1000.0);
    assert(v1.sq_length()==14.0);
    v1.clamp(0.5);
    assert(v1.length()==0.5);
    v1.norm();
    assert(v1.length()==1.0);
#endif
}

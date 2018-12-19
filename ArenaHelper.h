#pragma once

#include "model/Rules.h"
#include "Vec3D.h"

class ArenaHelper{
    double width;
    double height;
    double depth;
    double bottom_radius;
    double top_radius;
    double corner_radius;
    double goal_top_radius;
    double goal_width;
    double goal_height;
    double goal_depth;
    double goal_side_radius;

    std::pair<double, Vec3D> dan_to_arena_quarter(const Vec3D& point);
public:
    ArenaHelper(const model::Rules& rules);

    std::pair<double, Vec3D> dan_to_arena(Vec3D point);

};

#pragma once

#include "model/Rules.h"
#include "Vec3D.h"

class ArenaHelper{

    Vec3D ground_point ;
    Vec3D ground_normal ;
    Vec3D ceiling_point ;
    Vec3D ceiling_goal_point ;
    Vec3D ceiling_normal ;
    Vec3D side_x_point ;
    Vec3D side_x_goal_point ;
    Vec3D side_x_normal ;
    Vec3D side_z_goal_point ;
    Vec3D side_z_point ;
    Vec3D side_z_goal_normal ;
    Vec3D goal_top_corner_center ;
    Vec3D goal_outer_bottom_corner_center ;
    Vec3D corner_center ;
    double goal_flat_side ;
    double goal_flat_top ;
    double sq_two_radius ;
    double two_radius_2 ;
    double sq_two_radius_2 ;
    double top_corner_two_radius ;
    double sq_top_corner_two_radius ;
    double bottom_corner_two_radius ;
    double sq_bottom_corner_two_radius ;
    double goal_z_threshold ;
    double goal_z_back_radius_threshold ;
    double goal_back_corners_x_clamp_up ;
    double goal_back_corners_y_clamp_up ;
    double corner_x_threshold ;
    double corner_z_threshold ;
    double goal_top_plus_side_radius ;
    double goal_outer_corner_x_threshold ;
    double goal_inner_corner_x_threshold ;
    double goal_outer_corner_y_threshold ;
    double goal_inner_corner_y_threshold ;
    double half_width ;
    double half_depth ;
    double half_goal_width ;
    double goal_side_center_z ;
    double bottom_corner_x_threshold ;
    double bottom_corner_z_threshold ;
    double bottom_corner_x_goal_threshold ;
    double bottom_corner_x_goal_inside_threshold ;
    double top_corner_x_threshold ;
    double top_corner_y_threshold ;
    double top_corner_z_threshold ;
    double top_corner_2_x_threshold ;
    double top_corner_2_z_threshold ;


    void calc_help_fields();
public:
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

    ArenaHelper();
    ArenaHelper(const model::Rules& rules);

    std::pair<double, Vec3D> dan_to_arena_quarter(const Vec3D& point);
    std::pair<double, Vec3D> dan_to_arena_quarter_3(const Vec3D& point);
    std::pair<double, Vec3D> dan_to_arena_quarter_orig(const Vec3D& point);

    std::pair<double, Vec3D> dan_to_arena(Vec3D point);

};

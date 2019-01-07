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

    int counter_0{0};
    int counter_1{0};
    int counter_2{0};
    int counter_3{0};
    int counter_4{0};
    int counter_5{0};
    int counter_6{0};
    int counter_7{0};
    int counter_8{0};
    int counter_9{0};

    int counter_10{0};
    int counter_11{0};
    int counter_12{0};
    int counter_13{0};
    int counter_14{0};
    int counter_15{0};
    int counter_16{0};
    int counter_17{0};
    int counter_18{0};
    int counter_19{0};

    int counter_20{0};
    int counter_21{0};
    int counter_22{0};
    int counter_23{0};
    int counter_24{0};
    int counter_25{0};
    int counter_26{0};
    int counter_27{0};
    int counter_28{0};
    int counter_29{0};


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
//    ArenaHelper(const model::Rules& rules);

    std::pair<double, Vec3D> dan_to_arena_quarter(const Vec3D& point);
    std::pair<double, Vec3D> dan_to_arena_quarter_orig(const Vec3D& point);

    std::pair<double, Vec3D> dan_to_arena(Vec3D point);

};

inline std::pair<double, Vec3D> ArenaHelper::dan_to_arena(Vec3D point) {
    bool negate_x = point.x < 0;
    bool negate_z = point.z < 0;
    if (negate_x) {
        point.x *= -1.0;
    }
    if (negate_z) {
        point.z *= -1.0;
    }

    std::pair<double, Vec3D> result = dan_to_arena_quarter(point);

    if (negate_x) {
        result.second.x *= -1.0;
    }
    if (negate_z) {
        result.second.z *= -1.0;
    }
    return result;
}

inline void dan_to_plane(const Vec3D &point, const Vec3D &point_on_plane, const Vec3D &plane_normal,
                         std::pair<double, Vec3D> &dan) {
    double distance = (point - point_on_plane) * plane_normal;
    if (distance < dan.first) {
        dan.first = distance;
        dan.second = plane_normal;
    }
}

inline void dan_to_plane(double distance, const Vec3D &plane_normal, std::pair<double, Vec3D> &dan) {
    if (distance < dan.first) {
        dan.first = distance;
//        dan.second = plane_normal;
        dan.second.x = plane_normal.x;
        dan.second.y = plane_normal.y;
        dan.second.z = plane_normal.z;
    }
}

inline void dan_to_sphere_inner(const Vec3D &point, const Vec3D &sphere_center, double sphere_radius,
                                std::pair<double, Vec3D> &dan) {
    Vec3D temp = sphere_center - point;
    double len = temp.length();
    double distance = sphere_radius - len;
    if (distance < dan.first) {
        dan.first = distance;
        dan.second = temp / len;
    }
}

inline void dan_to_sphere_outer(const Vec3D &point, const Vec3D &sphere_center, double sphere_radius,
                                std::pair<double, Vec3D> &dan) {
    Vec3D temp = point - sphere_center;
    double len = temp.length();
    double distance = len - sphere_radius;
    if (distance < dan.first) {
        dan.first = distance;
        dan.second = temp / len;
    }
}


inline std::pair<double, Vec3D> ArenaHelper::dan_to_arena_quarter(const Vec3D &point) {

    std::pair<double, Vec3D> dan;// = std::make_pair<double, Vec3D>(9999999989.0, Vec3D());


    if (point.y > height/2.0){
        // Ceiling
//        dan_to_plane(height - point.y, ceiling_normal, dan);
        dan.first = height - point.y;
        dan.second.y = -1.0;

//        dan = std::make_pair<double, Vec3D>(9999999989.0, Vec3D());

    } else {
        // Ground
//        dan_to_plane(point.y, ground_normal, dan);
        dan.first = point.y;
        dan.second.y = 1.0;
//        dan = std::make_pair<double, Vec3D>(999999999.0, Vec3D());
    }

    if (((point.x < 20.0 && point.z < 27.0)) || (point.x < 17.0 && point.z < 30.0))
        return dan;

    // Side x
    dan_to_plane(half_width - point.x, side_x_normal, dan);
//    dan_to_plane(point, side_x_point, side_x_normal, dan);

    // Side z (goal)
//    dan_to_plane(point.z, side_z_goal_point, side_z_goal_normal, dan);
    dan_to_plane(side_z_goal_point.z - point.z, side_z_goal_normal, dan);

    // Side z


    if (point.x >= goal_flat_side || point.y >= goal_flat_top) {

//        dan_to_plane(point, side_z_point, side_z_goal_normal, dan);
        dan_to_plane(side_z_point.z - point.z, side_z_goal_normal, dan);
    } else {
        Vec3D V = Vec3D(point.x, point.y, 0.0);
        V -= goal_top_corner_center;
        if (V.x > 0 && V.y > 0 && V.sq_length() >= sq_two_radius) {
            dan_to_plane(side_z_point.z - point.z, side_z_goal_normal, dan);
            return dan;
        }

    }

    // Ceiling corners
    if (point.y > top_corner_y_threshold) {

        // Corner
        if (point.x > top_corner_2_x_threshold && point.z > top_corner_2_z_threshold) {
            Vec3D temp{point.x, 0.0, point.z};
            temp -= corner_center;
            if (temp.sq_length() > sq_top_corner_two_radius) {
                temp.norm();
                temp *= top_corner_two_radius;
                temp += corner_center;
                dan_to_sphere_inner(point, Vec3D(temp.x, top_corner_y_threshold, temp.z), top_radius, dan);
            }
        } else if (point.x > top_corner_x_threshold) { // Side x
            dan_to_sphere_inner(point, Vec3D(top_corner_x_threshold, top_corner_y_threshold, point.z), top_radius, dan);
        } else if (point.z > top_corner_z_threshold) { // Side z
            dan_to_sphere_inner(point, Vec3D(point.x, top_corner_y_threshold, top_corner_z_threshold), top_radius, dan);
        }
    } else if (point.y < bottom_radius) { // Bottom corners

        if ((point.x > corner_x_threshold) && (point.z > corner_z_threshold)) { // Corner
            Vec3D temp{point.x, 0.0, point.z};
//            temp.x = point.x;
//            temp.y = 0.0;
//            temp.z = point.z;
            temp -= corner_center;
            if (temp.sq_length() > sq_bottom_corner_two_radius) {
                temp.norm();
                temp *= bottom_corner_two_radius;
                temp += corner_center;
                dan_to_sphere_inner(point, Vec3D(temp.x, bottom_radius, temp.z), bottom_radius, dan);
            }
        } else if (point.x > bottom_corner_x_threshold) { // Side x
            dan_to_sphere_inner(point, Vec3D(bottom_corner_x_threshold, bottom_radius, point.z), bottom_radius,
                                dan);
        } else if ((point.z > bottom_corner_z_threshold) && (point.x >= bottom_corner_x_goal_threshold)) { // Side z
            dan_to_sphere_inner(point, Vec3D(point.x, bottom_radius, bottom_corner_z_threshold), bottom_radius,
                                dan);
        } else if ((point.z >= goal_side_center_z) &&
                   (point.x > bottom_corner_x_goal_inside_threshold)) { // Side x (goal)
            dan_to_sphere_inner(point, Vec3D(bottom_corner_x_goal_inside_threshold, bottom_radius, point.z),
                                bottom_radius, dan);
//        }
//        else if ((point.z >= goal_side_center_z) && (point.x > bottom_corner_x_goal_inside_threshold)) { // Side z (goal)
//            dan_to_sphere_inner(point, Vec3D(bottom_corner_x_goal_inside_threshold, bottom_radius, point.z),
//                                bottom_radius, dan);

//            if (point.z > (depth / 2) + goal_depth - bottom_radius) {
//                dan_to_sphere_inner_old(
//                        point,
//                        Vec3D(point.x,
//                              bottom_radius,
//                              (depth / 2) + goal_depth - bottom_radius),
//                        bottom_radius, dan);
//            }
        } else {
            // Goal outer corner
            Vec3D temp{point.x, 0.0, point.z};
            temp -= goal_outer_bottom_corner_center;
            if (temp.x < 0.0 && temp.z < 0.0 && (temp.sq_length() < sq_two_radius_2)) {
                temp.norm();
                temp *= two_radius_2;
                temp += goal_outer_bottom_corner_center;
                dan_to_sphere_inner(point, Vec3D(temp.x, bottom_radius, temp.z), bottom_radius, dan);
            }
        }
    } else if ((point.x > corner_x_threshold) && (point.z > corner_z_threshold)) { // Corner
        dan_to_sphere_inner(point, Vec3D{corner_x_threshold, point.y, corner_z_threshold}, corner_radius, dan);
    } else if (point.z >= goal_z_threshold) { // Side x & ceiling (goal)
        // x
//            dan_to_plane(point, side_x_goal_point, side_x_normal, dan);
        dan_to_plane(side_x_goal_point.x - point.x, side_x_normal, dan);

        // y
//            dan_to_plane(point, ceiling_goal_point, ceiling_normal, dan);
        dan_to_plane(ceiling_goal_point.z - point.z, ceiling_normal, dan);

        // Goal back corners (bottom_radius == goal_top_radius)
        if (point.z > goal_z_back_radius_threshold) {
            Vec3D temp = Vec3D(fmax(0, fmin(point.x, goal_back_corners_x_clamp_up)),
                               fmax(bottom_radius, fmin(point.y, goal_back_corners_y_clamp_up)),
                               goal_z_back_radius_threshold);
            dan_to_sphere_inner(point, temp, bottom_radius, dan);
        } else if ((point.z > goal_z_threshold) &&
                   (point.y > goal_inner_corner_y_threshold)) { // Goal inside top corners
            // Side x
            if (point.x > goal_inner_corner_x_threshold) {
                dan_to_sphere_inner(point, Vec3D(goal_inner_corner_x_threshold, goal_inner_corner_y_threshold, point.z),
                                    goal_top_radius, dan);
            }
        }
    } else if ((point.z < goal_z_threshold) && // TODO: Check optimization.
               (point.z >= half_depth - dan.first) &&
               (point.x < goal_outer_corner_x_threshold) &&
               (point.y < goal_outer_corner_y_threshold)
            ) { // Goal outer corner

        Vec3D V = Vec3D(point.x, point.y, 0.0);
        V -= goal_top_corner_center;
        if (V.x > 0.0 && V.y > 0.0) { // Top corner
            Vec3D temp = unit(V) * goal_top_plus_side_radius + goal_top_corner_center;
            temp.z = goal_side_center_z;

            dan_to_sphere_outer(point, temp, goal_side_radius, dan);
        }
        if (point.x >= half_goal_width - dan.first) { // Side x
            dan_to_sphere_outer(point, Vec3D(goal_outer_corner_x_threshold, point.y, goal_z_threshold),
                                goal_side_radius, dan);
        }
        if (point.y >= goal_height - dan.first) {// Ceiling
            dan_to_sphere_outer(point, Vec3D(point.x, goal_outer_corner_y_threshold, goal_z_threshold),
                                goal_side_radius, dan);
        }
    }


    return dan;
}

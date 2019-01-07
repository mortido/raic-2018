#include "ArenaHelper.h"

ArenaHelper::ArenaHelper() {
    width = 60;
    height = 20;
    depth = 80;
    bottom_radius = 3;
    top_radius = 7;
    corner_radius = 13;
    goal_top_radius = 3;
    goal_width = 30;
    goal_height = 10;
    goal_depth = 10;
    goal_side_radius = 1;

    calc_help_fields();
}

void ArenaHelper::calc_help_fields() {
    ground_point = Vec3D{0.0, 0.0, 0.0};
    ground_normal = Vec3D{0.0, 1.0, 0.0};

    ceiling_point = Vec3D{0.0, height, 0.0};
    ceiling_goal_point = Vec3D{0.0, goal_height, 0.0};
    ceiling_normal = Vec3D{0.0, -1.0, 0.0};

    side_x_point = Vec3D{width / 2.0, 0.0, 0.0};
    side_x_goal_point = Vec3D{goal_width / 2.0, 0.0, 0.0};
    side_x_normal = Vec3D{-1.0, 0.0, 0.0};

    side_z_goal_point = Vec3D{0.0, 0.0, (depth / 2.0) + goal_depth};
    side_z_point = Vec3D{0.0, 0.0, depth / 2.0};
    side_z_goal_normal = Vec3D{0.0, 0.0, -1.0};

    goal_top_corner_center = Vec3D{(goal_width / 2.0) - goal_top_radius, goal_height - goal_top_radius, 0.0};
    goal_outer_bottom_corner_center = Vec3D((goal_width / 2.0) + goal_side_radius, 0.0,
                                            (depth / 2.0) + goal_side_radius);
    corner_center = Vec3D{(width / 2) - corner_radius, 0.0, (depth / 2) - corner_radius};

    goal_flat_side = (goal_width / 2.0) + goal_side_radius;
    goal_flat_top = goal_height + goal_side_radius;
    sq_two_radius = (goal_top_radius + goal_side_radius) * (goal_top_radius + goal_side_radius);
    two_radius_2 = (bottom_radius + goal_side_radius);
    sq_two_radius_2 = two_radius_2 * two_radius_2;
    top_corner_two_radius = corner_radius - top_radius;
    top_corner_two_radius = corner_radius - top_radius;
    sq_top_corner_two_radius = top_corner_two_radius * top_corner_two_radius;
    bottom_corner_two_radius = corner_radius - bottom_radius;
    sq_bottom_corner_two_radius = bottom_corner_two_radius * bottom_corner_two_radius;
    goal_z_threshold = (depth / 2.0) + goal_side_radius;
    goal_z_back_radius_threshold = (depth / 2.0) + goal_depth - bottom_radius;
    goal_back_corners_x_clamp_up = (goal_width / 2.0) - bottom_radius;
    goal_back_corners_y_clamp_up = goal_height - goal_top_radius;
    corner_x_threshold = (width / 2.0) - corner_radius;
    corner_z_threshold = (depth / 2.0) - corner_radius;
    goal_top_plus_side_radius = goal_top_radius + goal_side_radius;
    goal_outer_corner_x_threshold = (goal_width / 2.0) + goal_side_radius;
    goal_inner_corner_x_threshold = (goal_width / 2.0) - goal_side_radius;
    goal_outer_corner_y_threshold = goal_height + goal_side_radius;
    goal_inner_corner_y_threshold = goal_height - goal_side_radius;
    half_width = width / 2.0;
    half_depth = depth / 2.0;
    half_goal_width = goal_width / 2.0;
    goal_side_center_z = (depth / 2.0) + goal_side_radius;

    bottom_corner_x_threshold = (width / 2.0) - bottom_radius;
    bottom_corner_z_threshold = (depth / 2.0) - bottom_radius;
    bottom_corner_x_goal_threshold = (goal_width / 2.0) + goal_side_radius;
    bottom_corner_x_goal_inside_threshold = (goal_width / 2.0) - bottom_radius;

    top_corner_x_threshold = (width / 2.0) - top_radius;
    top_corner_y_threshold = height - top_radius;
    top_corner_z_threshold = (depth / 2.0) - top_radius;
    top_corner_2_x_threshold = (width / 2.0) - corner_radius;
    top_corner_2_z_threshold = (depth / 2.0) - corner_radius;
}

inline void dan_to_plane_old(const Vec3D &point, const Vec3D &point_on_plane, const Vec3D &plane_normal,
                             std::pair<double, Vec3D> &dan) {
    double distance = (point - point_on_plane) * plane_normal;
    Vec3D normal = plane_normal;
    if (distance < dan.first) {
        dan.first = distance;
        dan.second = normal;
    }
}

/* ****************************** OLD IMPLEMENTATION TO COMPARE  ****************************** */

inline void
dan_to_sphere_inner_old(const Vec3D &point, const Vec3D &sphere_center, double sphere_radius,
                        std::pair<double, Vec3D> &dan) {
    double distance = sphere_radius - (point - sphere_center).length();
    Vec3D normal = unit(sphere_center - point);
    if (distance < dan.first) {
        dan.first = distance;
        dan.second = normal;
    }
}

inline void
dan_to_sphere_outer_old(const Vec3D &point, const Vec3D &sphere_center, double sphere_radius,
                        std::pair<double, Vec3D> &dan) {
    double distance = (point - sphere_center).length() - sphere_radius;
    Vec3D normal = unit(point - sphere_center);
    if (distance < dan.first) {
        dan.first = distance;
        dan.second = normal;
    }
}


std::pair<double, Vec3D> ArenaHelper::dan_to_arena_quarter_orig(const Vec3D &point) {

    auto dan = std::make_pair<double, Vec3D>(999999999.0, Vec3D());
    // Ground
    dan_to_plane_old(point, Vec3D(0, 0, 0), Vec3D(0, 1, 0), dan);

    // Ceiling
    dan_to_plane_old(point, Vec3D(0, height, 0), Vec3D(0, -1, 0), dan);

    // Side x
    dan_to_plane_old(point, Vec3D(width / 2, 0, 0), Vec3D(-1, 0, 0), dan);

    // Side z (goal)
    dan_to_plane_old(
            point,
            Vec3D(0, 0, (depth / 2) + goal_depth),
            Vec3D(0, 0, -1), dan);

    // Side z
    auto v = Vec3D(point.x, point.y) - Vec3D(
            (goal_width / 2) - goal_top_radius,
            goal_height - goal_top_radius);


    if ((point.x >= (goal_width / 2) + goal_side_radius)
        || (point.y >= goal_height + goal_side_radius)
           or (
                   v.x > 0
                   and v.y > 0
                   and v.length() >= goal_top_radius + goal_side_radius)) {
        dan_to_plane_old(point, Vec3D(0, 0, depth / 2), Vec3D(0, 0, -1), dan);
    }

    // Side x & ceiling (goal)
    if (point.z >= (depth / 2) + goal_side_radius) {
        // x
        dan_to_plane_old(
                point,
                Vec3D(goal_width / 2, 0, 0),
                Vec3D(-1, 0, 0), dan);
        // y
        dan_to_plane_old(point, Vec3D(0, goal_height, 0), Vec3D(0, -1, 0), dan);
    }

    // Goal back corners

    if (point.z > (depth / 2) + goal_depth - bottom_radius) {
        dan_to_sphere_inner_old(
                point,
                Vec3D(fmax(bottom_radius - (goal_width / 2), fmin(point.x, (goal_width / 2) - bottom_radius)),
                      fmax(bottom_radius, fmin(point.y, goal_height - goal_top_radius)),
                      (depth / 2) + goal_depth - bottom_radius),
                bottom_radius, dan);
    }

    // Corner
    if ((point.x > (width / 2) - corner_radius) && (
            point.z > (depth / 2) - corner_radius)) {
        dan_to_sphere_inner_old(
                point,
                Vec3D((width / 2) - corner_radius, point.y, (depth / 2) - corner_radius),
                corner_radius, dan);
    }

    // Goal outer corner
    if (point.z < (depth / 2) + goal_side_radius) {
        // Side x
        if (point.x < (goal_width / 2) + goal_side_radius) {
            dan_to_sphere_outer_old(
                    point,
                    Vec3D((goal_width / 2) + goal_side_radius,
                          point.y,
                          (depth / 2) + goal_side_radius),
                    goal_side_radius, dan);
        }
        // Ceiling
        if (point.y < goal_height + goal_side_radius) {
            dan_to_sphere_outer_old(
                    point,
                    Vec3D(point.x,
                          goal_height + goal_side_radius,
                          (depth / 2) + goal_side_radius),
                    goal_side_radius, dan);
        }
        // Top corner
        auto o = Vec3D(
                (goal_width / 2) - goal_top_radius,
                goal_height - goal_top_radius
        );
        v = Vec3D(point.x, point.y) - o;
        if (v.x > 0 && v.y > 0) {
            o = o + unit(v) * (goal_top_radius + goal_side_radius);
            dan_to_sphere_outer_old(
                    point,
                    Vec3D(o.x, o.y, (depth / 2) + goal_side_radius),
                    goal_side_radius, dan);
        }
    }

    // Goal inside top corners
    if ((point.z > (depth / 2) + goal_side_radius) && (point.y > goal_height - goal_top_radius)) {
        // Side x
        if (point.x > (goal_width / 2) - goal_top_radius) {
            dan_to_sphere_inner_old(
                    point,
                    Vec3D((goal_width / 2) - goal_top_radius,
                          goal_height - goal_top_radius,
                          point.z),
                    goal_top_radius, dan);
        }
        // Side z
        if (point.z > (depth / 2) + goal_depth - goal_top_radius) {
            dan_to_sphere_inner_old(
                    point,
                    Vec3D(point.x,
                          goal_height - goal_top_radius,
                          (depth / 2) + goal_depth - goal_top_radius),
                    goal_top_radius, dan);
        }

    }

    // Bottom corners
    if (point.y < bottom_radius) {
        // Side x
        if (point.x > (width / 2) - bottom_radius) {
            dan_to_sphere_inner_old(
                    point,
                    Vec3D((width / 2) - bottom_radius,
                          bottom_radius,
                          point.z),
                    bottom_radius, dan);
        }
        // Side z
        if ((point.z > (depth / 2) - bottom_radius)
            && (point.x >= (goal_width / 2) + goal_side_radius)) {
            dan_to_sphere_inner_old(
                    point,
                    Vec3D(point.x,
                          bottom_radius,
                          (depth / 2) - bottom_radius),
                    bottom_radius, dan);
        }
        // Side z (goal)
        if (point.z > (depth / 2) + goal_depth - bottom_radius) {
            dan_to_sphere_inner_old(
                    point,
                    Vec3D(point.x,
                          bottom_radius,
                          (depth / 2) + goal_depth - bottom_radius),
                    bottom_radius, dan);
        }
        // Goal outer corner
        auto o = Vec3D((goal_width / 2) + goal_side_radius,
                       (depth / 2) + goal_side_radius);

        v = Vec3D(point.x, point.z) - o;
        if (v.x < 0 && v.y < 0 &&
            v.length() < goal_side_radius + bottom_radius) {
            o = o + unit(v) * (goal_side_radius + bottom_radius);
            dan_to_sphere_inner_old(
                    point,
                    Vec3D(o.x, bottom_radius, o.y),
                    bottom_radius, dan);
        }

        // Side x (goal)
        if (point.z >= (depth / 2) + goal_side_radius &&
            point.x > (goal_width / 2) - bottom_radius) {
            dan_to_sphere_inner_old(
                    point,
                    Vec3D((goal_width / 2) - bottom_radius,
                          bottom_radius,
                          point.z),
                    bottom_radius, dan);
        }

        // Corner
        if (point.x > (width / 2) - corner_radius &&
            point.z > (depth / 2) - corner_radius) {
            auto corner_o = Vec3D(
                    (width / 2) - corner_radius,
                    (depth / 2) - corner_radius
            );
            auto n = Vec3D(point.x, point.z) - corner_o;
            double dist = n.length();
            if (dist > corner_radius - bottom_radius) {
                n /= dist;
                auto o2 = corner_o + n * (corner_radius - bottom_radius);
                dan_to_sphere_inner_old(
                        point,
                        Vec3D(o2.x, bottom_radius, o2.y),
                        bottom_radius, dan);
            }
        }
    }

    // Ceiling corners
    if (point.y > height - top_radius) {
        // Side x
        if (point.x > (width / 2) - top_radius) {
            dan_to_sphere_inner_old(
                    point,
                    Vec3D((width / 2) - top_radius,
                          height - top_radius,
                          point.z),
                    top_radius, dan);
        }
        // Side z
        if (point.z > (depth / 2) - top_radius) {
            dan_to_sphere_inner_old(
                    point,
                    Vec3D(point.x,
                          height - top_radius,
                          (depth / 2) - top_radius),
                    top_radius, dan);
        }
        // Corner
        if (point.x > (width / 2) - corner_radius &&
            point.z > (depth / 2) - corner_radius) {
            auto corner_o = Vec3D(
                    (width / 2) - corner_radius,
                    (depth / 2) - corner_radius
            );
            auto dv = Vec3D(point.x, point.z) - corner_o;
            if (dv.length() > corner_radius - top_radius) {
                auto n = unit(dv);
                auto o2 = corner_o + n * (corner_radius - top_radius);
                dan_to_sphere_inner_old(
                        point,
                        Vec3D(o2.x, height - top_radius, o2.y),
                        top_radius, dan);
            }
        }
    }

    return dan;
}

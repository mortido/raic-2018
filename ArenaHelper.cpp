#include "ArenaHelper.h"

ArenaHelper::ArenaHelper(const model::Rules &rules) {
//    rules.arena.bottom_radius

}

std::pair<double, Vec3D> ArenaHelper::dan_to_arena(Vec3D point) {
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

inline void
dan_sphere_inner(const Vec3D &point, const Vec3D &sphere_center, double sphere_radius, std::pair<double, Vec3D> &dan) {
    Vec3D temp = sphere_center - point;
    double len = temp.length();
    double distance = sphere_radius - len;
    if (distance < dan.first) {
        dan.first = distance;
        dan.second = temp / len;
    }
}

inline void
dan_sphere_outer(const Vec3D &point, const Vec3D &sphere_center, double sphere_radius, std::pair<double, Vec3D> &dan) {
    Vec3D temp = point - sphere_center;
    double len = temp.length();
    double distance = len - sphere_radius;
    if (distance < dan.first) {
        dan.first = distance;
        dan.second = temp / len;
    }
}


std::pair<double, Vec3D> ArenaHelper::dan_to_arena_quarter(const Vec3D &point) {

    auto dan = std::make_pair<double, Vec3D>(999999999.0, Vec3D());

    Vec3D ground_point = Vec3D{0.0, 0.0, 0.0};
    Vec3D ground_normal = Vec3D{0.0, 0.0, 0.0};

    Vec3D ceiling_point = Vec3D{0.0, height, 0.0};
    Vec3D ceiling_goal_point = Vec3D{0.0, goal_height, 0.0};
    Vec3D ceiling_normal = Vec3D{0.0, -1.0, 0.0};

    Vec3D side_x_point = Vec3D{width / 2.0, 0.0, 0.0};
    Vec3D side_x_goal_point = Vec3D{goal_width / 2.0, 0.0, 0.0};
    Vec3D side_x_normal = Vec3D{-1.0, 0.0, 0.0};

    Vec3D side_z_goal_point = Vec3D{0.0, 0.0, (depth / 2.0) + goal_depth};
    Vec3D side_z_point = Vec3D{0.0, 0.0, depth / 2.0};
    Vec3D side_z_goal_normal = Vec3D{0.0, 0.0, -1.0};

    Vec3D side_z_plane_corner = Vec3D{goal_width / 2.0 + goal_top_radius,
                                      goal_height + goal_top_radius, 0.0};

    double goal_flat_side = (goal_width / 2.0) + goal_side_radius;
    double goal_flat_top = goal_height + goal_side_radius;
    double sq_two_radius = (goal_top_radius + goal_side_radius) * (goal_top_radius + goal_side_radius);
    double goal_z_threshold = (depth / 2.0) + goal_side_radius;
    double goal_z_back_radius_threshold = (depth / 2.0) + goal_depth - bottom_radius;
    double goal_back_corners_x_clamp_up = (goal_width / 2.0) - bottom_radius;
    double goal_back_corners_y_clamp_up = goal_height - goal_top_radius;
    double corner_x_threshold = (width / 2.0) - corner_radius;
    double corner_z_threshold = (depth / 2.0) - corner_radius;


    // Ground
    dan_to_plane(point, ground_point, ground_normal, dan);

    // Ceiling
    dan_to_plane(point, ceiling_point, ceiling_normal, dan);

    // Side x
    dan_to_plane(point, side_x_point, side_x_normal, dan);

    // Side z (goal)
    dan_to_plane(point, side_z_goal_point, side_z_goal_normal, dan);

    // Side z
    Vec3D v = Vec3D(point.x, point.y, 0.0);
    v -= side_z_plane_corner;

    if (point.x >= goal_flat_side || point.y >= goal_flat_top ||
        (v.x > 0 && v.y > 0 && v.sq_length() >= sq_two_radius)) {

        dan_to_plane(point, side_z_point, side_z_goal_normal, dan);
    }

    // Side x & ceiling (goal)
    if (point.z >= goal_z_threshold) {
        // x
        dan_to_plane(point, side_x_goal_point, side_x_normal, dan);
        // y
        dan_to_plane(point, ceiling_goal_point, ceiling_normal, dan);
    }



    // Goal back corners (bottom_radius == goal_top_radius)
    if (point.z > goal_z_back_radius_threshold) {
        v = Vec3D(fmax(0, fmin(point.x, goal_back_corners_x_clamp_up)),
                  fmax(bottom_radius, fmin(point.y, goal_back_corners_y_clamp_up)),
                  goal_z_back_radius_threshold);
        dan_sphere_inner(point, v, bottom_radius, dan);
    }

    // Corner
    if ((point.x > corner_x_threshold) && (point.z > corner_z_threshold)) {
        dan_sphere_inner(point, Vec3D{corner_x_threshold, point.y, corner_z_threshold}, corner_radius, dan);
    }

    // Goal outer corner
    if point.z < (arena.depth / 2) + arena.goal_side_radius:
// Side x
    if point.x < (arena.goal_width / 2) + arena.goal_side_radius:
    dan = min(dan, dan_to_sphere_outer(
            point,
            (
                    (arena.goal_width / 2) + arena.goal_side_radius,
                            point.y,
                            (arena.depth / 2) + arena.goal_side_radius
            ),
            arena.goal_side_radius))
// Ceiling
    if point.y < arena.goal_height + arena.goal_side_radius:
    dan = min(dan, dan_to_sphere_outer(
            point,
            (
                    point.x,
                            arena.goal_height + arena.goal_side_radius,
                            (arena.depth / 2) + arena.goal_side_radius
            ),
            arena.goal_side_radius))
// Top corner
    let o = (
            (arena.goal_width / 2) - arena.goal_top_radius,
                    arena.goal_height - arena.goal_top_radius
    )
    let v = (point.x, point.y) - o
    if v.x > 0 and v.y > 0:
    let o = o + normalize(v) * (arena.goal_top_radius + arena.goal_side_radius)
    dan = min(dan, dan_to_sphere_outer(
            point,
            (o.x, o.y, (arena.depth / 2) + arena.goal_side_radius),
            arena.goal_side_radius))


    return dan;
}

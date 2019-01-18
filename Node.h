#pragma once

#include <vector>
#include <map>
#include <memory>
#include <math.h>
#include "model/Action.h"
#include "Constants.h"
#include "Units.h"

using namespace std;

class Node {
public:
    Node * parent{nullptr};
    map<int, unique_ptr<Node>> children;
    double score{0.0};
    int visits{0};

    Node *select(double exploration_param);
    Node *select_best();

    void apply_move(model::Action &action);
    void apply_move(RobotUnit &robot);
};

inline Node *Node::select_best() {
    Node *selected = nullptr;
    double best_score = -1.0;
    for (auto const&[key, child] : children) {
//        double s = children[i]->visits; // TODO: aternative.
        double s = child->score / child->visits;

        if (s > best_score) {
            best_score = s;
            selected = child.get();
        }
    }
    return selected;
}

inline Node *Node::select(double exploration_param) {
    Node *selected = nullptr;
    double best_score = -1.0;
    for (auto const&[key, child] : children) {
//        double s = children[i]->score / children[i]->visits + exploration_param * sqrt(log(visits)) / sqrt(children[i]->visits); // TODO: aternative.
        double s = child->score / child->visits + exploration_param * sqrt(log(visits) / child->visits);

        if (s > best_score) {
            best_score = s;
            selected = child.get();
        }
    }
    return selected;
}

inline void Node::apply_move(model::Action &action) {
    action.use_nitro = false;
    action.jump_speed = ROBOT_MAX_JUMP_SPEED;
    action.target_velocity_x = 0.0;
    action.target_velocity_y = 0.0;
    action.target_velocity_z = 0.0;
}

inline void Node::apply_move(RobotUnit &robot) {
    robot.use_nitro = false;
    robot.radius_change_speed = ROBOT_MAX_JUMP_SPEED;
    robot.target_velocity = Vec3D::ZERO;
}

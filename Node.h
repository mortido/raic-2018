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
    Node *parent{nullptr};
    map<int, Node *> children;
    double score{0.0};
    int visits{0};
    int child_visits_sum{0};

    int select_ucb(double exploration_param);

    int get_best_action();

    bool populate_best_solution(vector<int> &solution);

    Node *create_children(int action, Node *pool_node);

    void reset();

    explicit inline Node(Node *p = nullptr);
};


inline bool Node::populate_best_solution(vector<int> &solution) {
    if (children.empty()) {
        return false;
    }


    // Skip one.
    int action = get_best_action();
    Node *curr = children[action];

    int i = 0;
    while (!curr->children.empty()) {
        action = curr->get_best_action();
        solution[i++] = action;

        curr = curr->children[action];
    }

    while (i < solution.size()) {
        // Add last action one more time.
        solution[i++] = action;
    }

    return true;
}

inline int Node::get_best_action() {
    int selected{-1};
    double best_score = -1000000000.0;
    for (auto const&[key, child] : children) {
//        double s = children[i]->visits; // TODO: aternative.
        double s = child->score / child->visits;

        if (s > best_score) {
            best_score = s;
            selected = key;
        }
    }
    return selected;
}

inline int Node::select_ucb(double exploration_param) {
    int selected = -1;
    double best_score = -1.0;
    for (auto const&[key, child] : children) {
//        double s = children[i]->score / children[i]->visits + exploration_param * sqrt(log(visits)) / sqrt(children[i]->visits); // TODO: aternative.
        double s = child->score / child->visits + exploration_param * sqrt(log(child_visits_sum) /
                                                                           child->visits); // TODO: VISITS SHOULD BE == SUM(child_visits)
        if (s > best_score) {
            best_score = s;
            selected = key;
        }
    }
    return selected;
}

inline void Node::reset() {
    visits = 0;
    score = 0;
//    for (auto const&[key, child] : children) {
//        child->reset();
//    }
    children.clear();
}

inline Node *Node::create_children(int action, Node *pool_node) {

    if (children.find(action) == children.end()) {
        pool_node->parent = this;
        children[action] = pool_node;
        pool_node->reset();
    }

    return children[action];
}

inline Node::Node(Node *p) {
    parent = p;
}

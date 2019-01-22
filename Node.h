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
    map<int, unique_ptr<Node>> children;
    double score{0.0};
    int visits{0};

    Node *select(double exploration_param);

    Node *create_children(int action);

    int select_best();

    void reset();

    inline Node(Node *p = nullptr);
};

inline int Node::select_best() {
    int selected = -1;
    double best_score = -1.0;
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

inline void Node::reset() {
    visits = 0;
    score = 0;
    children.clear();
}

inline Node *Node::create_children(int action) {

    if (children.find(action) == children.end()) {
        children[action] = std::make_unique<Node>(this);
    }

    return children[action].get();
}

inline Node::Node(Node *p) {
    parent = p;
}

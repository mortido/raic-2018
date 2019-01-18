#pragma once

class Node{
public:
    void select();

    int direction;
    bool jump;
    bool nitro;

};

inline void Node::select() {
//    double ucb = (score / (visits_of_child * scale_param)) + exploration_param * Sqrt(Log(visits of parent)) * (1/Sqrt(visits_of_child);
//    double ucb = (score / (visits_of_child * scale_param)) + exploration_param * Sqrt(Log(visits_of_parent)/visits_of_child);
}
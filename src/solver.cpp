#include "solver.h"

#include <algorithm>
#include <map>
#include <queue>
#include <tuple>

const Load BOAT_LOADS[5] = {{1, 0}, {2, 0}, {0, 1}, {0, 2}, {1, 1}};

bool isValid(const State& s, int totalM, int totalC) {
    int mRight = totalM - s.mLeft;
    int cRight = totalC - s.cLeft;

    if (s.mLeft < 0 || s.cLeft < 0 || s.mLeft > totalM || s.cLeft > totalC) return false;
    if (s.mLeft > 0 && s.cLeft > s.mLeft) return false;   // left bank outnumbered
    if (mRight > 0 && cRight > mRight) return false;      // right bank outnumbered
    return true;
}

State applyMove(const State& s, const Load& load) {
    if (s.boatLeft) {
        return {s.mLeft - load.m, s.cLeft - load.c, false};
    }
    return {s.mLeft + load.m, s.cLeft + load.c, true};
}

std::vector<Step> nextStates(const State& s, int totalM, int totalC) {
    std::vector<Step> result;
    for (const Load& load : BOAT_LOADS) {
        State next = applyMove(s, load);
        if (isValid(next, totalM, totalC)) {
            result.push_back({next, load});
        }
    }
    return result;
}

namespace {
// Key used to remember visited states in a std::map.
std::tuple<int, int, bool> key(const State& s) {
    return std::make_tuple(s.mLeft, s.cLeft, s.boatLeft);
}
}

std::vector<Step> solve(int totalM, int totalC) {
    const State start = {totalM, totalC, true};
    const State goal = {0, 0, false};

    // parent[state] = (previous state, load used); the start has no parent
    std::map<std::tuple<int, int, bool>, Step> parent;
    std::queue<State> frontier;
    parent[key(start)] = {start, {0, 0}};
    frontier.push(start);

    bool found = false;
    while (!frontier.empty()) {
        State current = frontier.front();
        frontier.pop();
        if (current == goal) {
            found = true;
            break;
        }
        for (const Step& next : nextStates(current, totalM, totalC)) {
            if (parent.find(key(next.state)) == parent.end()) {
                parent[key(next.state)] = {current, next.load};
                frontier.push(next.state);
            }
        }
    }
    if (!found) return {};

    // Walk back from the goal to the start
    std::vector<Step> path;
    State s = goal;
    while (!(s == start)) {
        const Step& p = parent[key(s)];
        path.push_back({s, p.load});
        s = p.state;
    }
    path.push_back({start, {0, 0}});
    std::reverse(path.begin(), path.end());
    return path;
}

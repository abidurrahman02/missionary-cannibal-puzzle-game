// State-space model and BFS solver for the Missionaries and Cannibals puzzle.
#ifndef SOLVER_H
#define SOLVER_H

#include <vector>

// A state: how many missionaries and cannibals are on the LEFT bank,
// and whether the boat is on the left bank.
struct State {
    int mLeft;
    int cLeft;
    bool boatLeft;

    bool operator==(const State& other) const {
        return mLeft == other.mLeft && cLeft == other.cLeft && boatLeft == other.boatLeft;
    }
};

// One boat crossing: how many missionaries and cannibals are on board.
struct Load {
    int m;
    int c;
};

// One step of a solution: the state reached and the load that got there.
struct Step {
    State state;
    Load load;   // {0, 0} for the starting state
};

// Every load the boat can carry (1 or 2 people).
extern const Load BOAT_LOADS[5];

// True when no bank has missionaries outnumbered by cannibals.
bool isValid(const State& s, int totalM = 3, int totalC = 3);

// Move the boat across with the given load.
State applyMove(const State& s, const Load& load);

// All valid states reachable in one crossing.
std::vector<Step> nextStates(const State& s, int totalM = 3, int totalC = 3);

// Breadth-first search for the shortest solution.
// Returns the steps from the start to the goal, or an empty vector if unsolvable.
std::vector<Step> solve(int totalM = 3, int totalC = 3);

#endif

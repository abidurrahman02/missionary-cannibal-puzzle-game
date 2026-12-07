// Unit tests for the puzzle logic and the raster algorithms (no window needed).
//
//   g++ -std=c++17 -Isrc tests/test_logic.cpp src/solver.cpp src/raster.cpp -o test_logic
//   ./test_logic

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <string>

#include "raster.h"
#include "solver.h"

static int passed = 0;
static int failed = 0;

#define CHECK(name, ...)                                   \
    do {                                                         \
        if (__VA_ARGS__) {                                         \
            passed++;                                            \
            std::printf("  ok   %s\n", name);                    \
        } else {                                                 \
            failed++;                                            \
            std::printf("  FAIL %s  (line %d)\n", name, __LINE__); \
        }                                                        \
    } while (0)

int main() {
    std::printf("Puzzle logic\n");
    CHECK("start state is valid", isValid({3, 3, true}));
    CHECK("goal state is valid", isValid({0, 0, false}));
    CHECK("left bank outnumbered is invalid", !isValid({1, 2, true}));
    CHECK("right bank outnumbered is invalid", !isValid({2, 1, false}));
    CHECK("bank with no missionaries is allowed", isValid({0, 2, true}));

    State moved = applyMove({3, 3, true}, {1, 1});
    CHECK("moving the boat changes sides", moved == State{2, 2, false});

    bool allValid = true;
    for (const Step& s : nextStates({3, 3, true})) allValid = allValid && isValid(s.state);
    CHECK("every successor state is valid", allValid);

    std::vector<Step> path = solve();
    CHECK("BFS finds a solution", !path.empty());
    CHECK("solution starts at (3,3,left)", !path.empty() && path.front().state == State{3, 3, true});
    CHECK("solution ends at (0,0,right)", !path.empty() && path.back().state == State{0, 0, false});
    CHECK("solution uses the minimum 11 crossings", path.size() == 12);
    bool pathValid = true;
    for (const Step& s : path) pathValid = pathValid && isValid(s.state);
    CHECK("every state on the path is valid", pathValid);
    CHECK("4 missionaries and 4 cannibals is unsolvable", solve(4, 4).empty());

    std::printf("Raster algorithms\n");
    bool onCircle = true;
    for (const Pixel& p : midpointCircle(0, 0, 20)) {
        onCircle = onCircle && std::fabs(std::hypot(p.first, p.second) - 20) <= 1.0;
    }
    CHECK("midpoint circle points lie on the circle", onCircle);
    CHECK("midpoint circle is symmetric", midpointCircle(0, 0, 10).size() % 4 == 0);

    std::vector<Pixel> line = bresenhamLine(0, 0, 10, 4);
    bool connected = true;
    for (size_t i = 1; i < line.size(); i++) {
        connected = connected && std::abs(line[i].first - line[i - 1].first) <= 1
                              && std::abs(line[i].second - line[i - 1].second) <= 1;
    }
    CHECK("Bresenham line has the right endpoints",
          line.front() == Pixel(0, 0) && line.back() == Pixel(10, 4));
    CHECK("Bresenham line has no gaps", connected);
    CHECK("Bresenham handles steep and reversed lines",
          bresenhamLine(3, 9, 3, 5).back() == Pixel(3, 5) && bresenhamLine(0, 0, 2, 8).size() == 9);
    CHECK("DDA matches Bresenham on a diagonal", ddaLine(0, 0, 5, 5) == bresenhamLine(0, 0, 5, 5));

    std::vector<double> boat = ddaPath(330, 670, 6);
    CHECK("DDA path starts and ends at the right places",
          boat.front() == 330 && std::fabs(boat.back() - 670) < 1e-9);
    CHECK("translation moves a point", translatePoint({1, 2}, 10, 20) == Pixel(11, 22));
    CHECK("scaling around a pivot", scalePoint({110, 50}, {100, 50}, 2.0, 1.0) == Pixel(120, 50));

    std::printf("\n%d passed, %d failed\n", passed, failed);
    return failed == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}

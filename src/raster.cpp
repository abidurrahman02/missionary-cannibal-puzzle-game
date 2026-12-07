#include "raster.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <set>

std::vector<Pixel> midpointCircle(int xc, int yc, int r) {
    std::set<Pixel> points;   // a set removes duplicates where octants meet
    int x = 0;
    int y = r;
    int p = 1 - r;            // initial decision parameter

    while (x <= y) {
        const int dx[8] = {x, y, -x, -y, x, y, -x, -y};
        const int dy[8] = {y, x, y, x, -y, -x, -y, -x};
        for (int i = 0; i < 8; i++) {
            points.insert({xc + dx[i], yc + dy[i]});
        }
        x++;
        if (p < 0) {
            p += 2 * x + 1;
        } else {
            y--;
            p += 2 * (x - y) + 1;
        }
    }
    return std::vector<Pixel>(points.begin(), points.end());
}

std::vector<Pixel> bresenhamLine(int x0, int y0, int x1, int y1) {
    std::vector<Pixel> points;
    int dx = std::abs(x1 - x0);
    int dy = -std::abs(y1 - y0);
    int sx = x0 < x1 ? 1 : -1;
    int sy = y0 < y1 ? 1 : -1;
    int err = dx + dy;

    while (true) {
        points.push_back({x0, y0});
        if (x0 == x1 && y0 == y1) break;
        int e2 = 2 * err;
        if (e2 >= dy) {
            err += dy;
            x0 += sx;
        }
        if (e2 <= dx) {
            err += dx;
            y0 += sy;
        }
    }
    return points;
}

std::vector<Pixel> ddaLine(int x0, int y0, int x1, int y1) {
    int dx = x1 - x0;
    int dy = y1 - y0;
    int steps = std::max(std::abs(dx), std::abs(dy));
    if (steps == 0) return {{x0, y0}};

    double xInc = static_cast<double>(dx) / steps;
    double yInc = static_cast<double>(dy) / steps;
    double x = x0;
    double y = y0;
    std::vector<Pixel> points;
    for (int i = 0; i <= steps; i++) {
        points.push_back({static_cast<int>(std::lround(x)), static_cast<int>(std::lround(y))});
        x += xInc;
        y += yInc;
    }
    return points;
}

std::vector<double> ddaPath(double x0, double x1, double step) {
    double distance = x1 - x0;
    int n = std::max(1, static_cast<int>(std::fabs(distance) / step));
    std::vector<double> path;
    for (int i = 0; i <= n; i++) {
        path.push_back(x0 + distance * i / n);
    }
    return path;
}

Pixel translatePoint(Pixel p, int tx, int ty) {
    return {p.first + tx, p.second + ty};
}

Pixel scalePoint(Pixel p, Pixel pivot, double sx, double sy) {
    return {static_cast<int>(std::lround(pivot.first + (p.first - pivot.first) * sx)),
            static_cast<int>(std::lround(pivot.second + (p.second - pivot.second) * sy))};
}

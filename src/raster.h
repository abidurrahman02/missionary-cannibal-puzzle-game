// Classic raster algorithms, implemented from scratch.
// Each function returns the pixels it would light, so the algorithms can be
// tested on their own and then plotted with putpixel().
#ifndef RASTER_H
#define RASTER_H

#include <utility>
#include <vector>

using Pixel = std::pair<int, int>;

// Midpoint Circle Algorithm (integer arithmetic, 8-way symmetry).
std::vector<Pixel> midpointCircle(int xc, int yc, int r);

// Bresenham's Line Algorithm for any slope.
std::vector<Pixel> bresenhamLine(int x0, int y0, int x1, int y1);

// Digital Differential Analyzer line.
std::vector<Pixel> ddaLine(int x0, int y0, int x1, int y1);

// DDA-style interpolation of x positions, used to animate the boat smoothly.
std::vector<double> ddaPath(double x0, double x1, double step);

// 2D transformations on a point
Pixel translatePoint(Pixel p, int tx, int ty);
Pixel scalePoint(Pixel p, Pixel pivot, double sx, double sy);

#endif

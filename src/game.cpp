// Missionaries and Cannibals River Crossing Game
// C++ with graphics.h (WinBGIm) - CSE-412 Computer Graphics Lab, DIU
//
// Controls
//   Click a person   put them on the boat / take them off (boat holds 2)
//   Space            sail the boat across
//   S                watch the computer solve the puzzle (BFS)
//   R                restart
//   N                switch between day and night themes
//   Q / Esc          quit
//
// Rule: on either bank, cannibals may never outnumber missionaries
// (unless there are no missionaries on that bank).

#include <graphics.h>

#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

#include "raster.h"
#include "solver.h"

namespace {

const int WIDTH = 1000;
const int HEIGHT = 600;
const int WATER_Y = 360;          // top of the water
const int BANK_W = 260;           // width of each river bank
const int BOAT_LEFT_X = 330;
const int BOAT_RIGHT_X = 670;
const int BOAT_Y = 380;           // boat deck line
const int FRAME_MS = 16;          // about 60 frames per second

enum Side { LEFT_BANK, RIGHT_BANK, ON_BOAT };

struct Person {
    char kind;   // 'M' or 'C'
    Side side;
    int x;
    int y;
};

struct Theme {
    int sky, water, bank, grass, sun, text;
};

Theme dayTheme() {
    return {COLOR(135, 206, 235), COLOR(30, 111, 184), COLOR(139, 90, 43),
            COLOR(76, 175, 80), COLOR(255, 215, 0), COLOR(16, 32, 48)};
}

Theme nightTheme() {
    return {COLOR(11, 26, 51), COLOR(13, 59, 102), COLOR(92, 58, 30),
            COLOR(46, 107, 48), COLOR(244, 241, 201), COLOR(240, 240, 240)};
}

// ------------------------------------------------------------------ game state
std::vector<Person> people;
Side boatSide = LEFT_BANK;
double boatX = BOAT_LEFT_X;
bool night = false;
bool gameOver = false;
int moves = 0;
std::string message;

// Boat animation
std::vector<double> sailPath;
size_t sailFrame = 0;

// Auto-solve
std::vector<Step> plan;
size_t planStep = 0;
bool autoSolving = false;
int autoWait = 0;

int countOn(Side side, char kind = 0) {
    int n = 0;
    for (const Person& p : people) {
        if (p.side == side && (kind == 0 || p.kind == kind)) n++;
    }
    return n;
}

bool sailing() {
    return sailFrame < sailPath.size();
}

// Position everyone on the banks or in the boat.
void layout() {
    int slot[2][2] = {{0, 0}, {0, 0}};   // [bank][row]
    int boatSlot = 0;
    for (Person& p : people) {
        int row = p.kind == 'M' ? 0 : 1;
        if (p.side == ON_BOAT) {
            p.x = static_cast<int>(boatX) - 25 + 50 * boatSlot++;
            p.y = BOAT_Y - 38;
        } else {
            int bank = p.side == LEFT_BANK ? 0 : 1;
            int i = slot[bank][row]++;
            p.x = bank == 0 ? 40 + 70 * i : WIDTH - 40 - 70 * i;
            p.y = 255 + row * 80;
        }
    }
}

void reset() {
    people.clear();
    for (int i = 0; i < 3; i++) people.push_back({'M', LEFT_BANK, 0, 0});
    for (int i = 0; i < 3; i++) people.push_back({'C', LEFT_BANK, 0, 0});
    boatSide = LEFT_BANK;
    boatX = BOAT_LEFT_X;
    gameOver = false;
    autoSolving = false;
    moves = 0;
    sailPath.clear();
    sailFrame = 0;
    message = "Click people to board, then press SPACE to sail. Press S to auto-solve.";
    layout();
}

// ------------------------------------------------------------------ drawing
void plot(const std::vector<Pixel>& pixels, int color) {
    for (const Pixel& px : pixels) putpixel(px.first, px.second, color);
}

void thickPlot(const std::vector<Pixel>& pixels, int color) {
    for (const Pixel& px : pixels) {
        putpixel(px.first, px.second, color);
        putpixel(px.first + 1, px.second, color);
        putpixel(px.first, px.second + 1, color);
    }
}

void filledRect(int left, int top, int right, int bottom, int color) {
    setfillstyle(SOLID_FILL, color);
    bar(left, top, right, bottom);
}

void drawScene(const Theme& t) {
    filledRect(0, 0, WIDTH, WATER_Y, t.sky);
    filledRect(0, WATER_Y, WIDTH, HEIGHT, t.water);
    filledRect(0, 300, BANK_W, HEIGHT, t.bank);                  // left bank
    filledRect(WIDTH - BANK_W, 300, WIDTH, HEIGHT, t.bank);      // right bank
    filledRect(0, 290, BANK_W, 302, t.grass);
    filledRect(WIDTH - BANK_W, 290, WIDTH, 302, t.grass);

    // Sun or moon: filled ring by ring with the Midpoint Circle Algorithm
    for (int r = 1; r <= 35; r++) {
        plot(midpointCircle(820, 90, r), t.sun);
    }

    // Small waves drawn with the DDA line algorithm
    for (int x = BANK_W + 20; x < WIDTH - BANK_W - 30; x += 60) {
        plot(ddaLine(x, 470, x + 20, 465), COLOR(120, 180, 230));
        plot(ddaLine(x + 20, 465, x + 40, 470), COLOR(120, 180, 230));
    }
}

void drawBoat() {
    int x = static_cast<int>(boatX);
    // Hull corners, then a 2D scaling transformation makes the boat a little wider
    Pixel hull[4] = {{x - 70, BOAT_Y}, {x + 70, BOAT_Y}, {x + 50, BOAT_Y + 30}, {x - 50, BOAT_Y + 30}};
    for (Pixel& p : hull) p = scalePoint(p, {x, BOAT_Y}, 1.1, 1.0);

    int poly[8];
    for (int i = 0; i < 4; i++) {
        poly[2 * i] = hull[i].first;
        poly[2 * i + 1] = hull[i].second;
    }
    setcolor(COLOR(139, 69, 19));
    setfillstyle(SOLID_FILL, COLOR(139, 69, 19));
    fillpoly(4, poly);

    // Outline with Bresenham's Line Algorithm
    for (int i = 0; i < 4; i++) {
        const Pixel& a = hull[i];
        const Pixel& b = hull[(i + 1) % 4];
        thickPlot(bresenhamLine(a.first, a.second, b.first, b.second), COLOR(93, 58, 26));
    }
}

void drawPerson(const Person& p) {
    int body = p.kind == 'M' ? WHITE : COLOR(214, 40, 40);
    int outline = COLOR(34, 34, 34);

    // Head
    setcolor(outline);
    setfillstyle(SOLID_FILL, body);
    fillellipse(p.x, p.y - 20, 11, 11);

    // Body, arms and legs (Bresenham lines)
    thickPlot(bresenhamLine(p.x, p.y - 9, p.x, p.y + 14), outline);
    thickPlot(bresenhamLine(p.x - 12, p.y, p.x + 12, p.y), outline);
    thickPlot(bresenhamLine(p.x, p.y + 14, p.x - 9, p.y + 30), outline);
    thickPlot(bresenhamLine(p.x, p.y + 14, p.x + 9, p.y + 30), outline);

    // Label
    char label[2] = {p.kind, '\0'};
    setcolor(p.side == ON_BOAT ? WHITE : outline);
    settextjustify(CENTER_TEXT, TOP_TEXT);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
    outtextxy(p.x, p.y + 34, label);
}

void drawHud(const Theme& t) {
    settextjustify(CENTER_TEXT, TOP_TEXT);
    setcolor(t.text);
    settextstyle(BOLD_FONT, HORIZ_DIR, 2);
    outtextxy(WIDTH / 2, 18, const_cast<char*>("Missionaries (M) and Cannibals (C)"));

    char counter[40];
    std::snprintf(counter, sizeof(counter), "Crossings: %d", moves);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
    outtextxy(WIDTH / 2, 52, counter);

    setcolor(WHITE);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
    outtextxy(WIDTH / 2, HEIGHT - 28, const_cast<char*>(message.c_str()));
}

void drawFrame() {
    Theme t = night ? nightTheme() : dayTheme();
    drawScene(t);
    drawBoat();
    for (const Person& p : people) drawPerson(p);
    drawHud(t);
}

// ------------------------------------------------------------------ rules
State currentState() {
    int mLeft = countOn(LEFT_BANK, 'M');
    int cLeft = countOn(LEFT_BANK, 'C');
    if (boatSide == LEFT_BANK) {   // passengers count on the bank the boat is at
        mLeft += countOn(ON_BOAT, 'M');
        cLeft += countOn(ON_BOAT, 'C');
    }
    return {mLeft, cLeft, boatSide == LEFT_BANK};
}

void checkState() {
    if (!isValid(currentState())) {
        message = "Game over! Cannibals outnumbered missionaries. Press R to retry.";
        gameOver = true;
        autoSolving = false;
    } else if (countOn(RIGHT_BANK) == 6) {
        char text[80];
        std::snprintf(text, sizeof(text), "You solved it in %d crossings! Press R to play again.", moves);
        message = text;
        gameOver = true;
        autoSolving = false;
    } else {
        message = autoSolving ? "Solving with breadth-first search..." : "Good move. Keep going!";
    }
}

// ------------------------------------------------------------------ actions
void startSailing() {
    if (sailing() || gameOver) return;
    if (countOn(ON_BOAT) == 0) {
        message = "The boat needs at least one person to row.";
        return;
    }
    // Translation animation: x positions interpolated with DDA
    sailPath = ddaPath(boatX, boatSide == LEFT_BANK ? BOAT_RIGHT_X : BOAT_LEFT_X, 6.0);
    sailFrame = 0;
}

void finishCrossing() {
    boatSide = boatSide == LEFT_BANK ? RIGHT_BANK : LEFT_BANK;
    moves++;
    for (Person& p : people) {
        if (p.side == ON_BOAT) p.side = boatSide;
    }
    layout();
    checkState();
}

void onClick(int x, int y) {
    if (sailing() || gameOver || autoSolving) return;
    for (Person& p : people) {
        if (std::abs(p.x - x) < 20 && y > p.y - 32 && y < p.y + 32) {
            if (p.side == ON_BOAT) {
                p.side = boatSide;
            } else if (p.side == boatSide && countOn(ON_BOAT) < 2) {
                p.side = ON_BOAT;
            } else if (p.side != boatSide) {
                message = "That person is on the other bank.";
            } else {
                message = "The boat holds only two people.";
            }
            layout();
            return;
        }
    }
}

void startAutoSolve() {
    reset();
    plan = solve();
    planStep = 1;   // step 0 is the starting state
    autoSolving = true;
    autoWait = 30;
    char text[80];
    std::snprintf(text, sizeof(text), "Solving with breadth-first search (%d crossings)...",
                  static_cast<int>(plan.size()) - 1);
    message = text;
}

// Called every frame while auto-solving: load the next group and sail.
void autoSolveTick() {
    if (!autoSolving || sailing() || gameOver) return;
    if (autoWait > 0) {
        autoWait--;
        return;
    }
    if (planStep >= plan.size()) {
        autoSolving = false;
        return;
    }
    Load load = plan[planStep++].load;
    int needM = load.m;
    int needC = load.c;
    for (Person& p : people) {
        if (p.side != boatSide) continue;
        if (p.kind == 'M' && needM > 0) { p.side = ON_BOAT; needM--; }
        else if (p.kind == 'C' && needC > 0) { p.side = ON_BOAT; needC--; }
    }
    layout();
    startSailing();
    autoWait = 20;
}

void handleKey(int key) {
    switch (key) {
        case ' ': if (!autoSolving) startSailing(); break;
        case 's': case 'S': startAutoSolve(); break;
        case 'r': case 'R': reset(); break;
        case 'n': case 'N': night = !night; break;
        default: break;
    }
}

}  // namespace

int main() {
    initwindow(WIDTH, HEIGHT, "Missionaries and Cannibals - River Crossing");
    reset();

    int page = 0;
    bool running = true;
    while (running) {
        // Input
        if (ismouseclick(WM_LBUTTONDOWN)) {
            int mx;
            int my;
            getmouseclick(WM_LBUTTONDOWN, mx, my);
            onClick(mx, my);
        }
        while (kbhit()) {
            int key = getch();
            if (key == 'q' || key == 'Q' || key == 27) running = false;
            else handleKey(key);
        }

        // Update
        if (sailing()) {
            boatX = sailPath[sailFrame++];
            layout();
            if (!sailing()) finishCrossing();
        }
        autoSolveTick();

        // Draw off-screen, then show the finished frame (double buffering: no flicker)
        setactivepage(page);
        cleardevice();
        drawFrame();
        setvisualpage(page);
        page = 1 - page;

        delay(FRAME_MS);
    }

    closegraph();
    return 0;
}

# Build with MinGW + WinBGIm on Windows:   mingw32-make
# Run the logic tests (any OS):            make test

CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Isrc
LIBS     = -lbgi -lgdi32 -lcomdlg32 -luuid -loleaut32 -lole32
SOURCES  = src/game.cpp src/solver.cpp src/raster.cpp

game.exe: $(SOURCES)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o game.exe $(LIBS)

test: tests/test_logic.cpp src/solver.cpp src/raster.cpp
	$(CXX) $(CXXFLAGS) tests/test_logic.cpp src/solver.cpp src/raster.cpp -o test_logic
	./test_logic

clean:
	rm -f game.exe test_logic test_logic.exe

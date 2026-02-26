# ============================================================
#  Makefile  –  alternative to CMake (Linux / macOS)
# ============================================================
CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
SFML     = -lsfml-graphics -lsfml-window -lsfml-system
SRC      = main.cpp Maze.cpp Player.cpp Game.cpp
OUT      = ManInTheMaze

all:
	$(CXX) $(CXXFLAGS) $(SRC) -o $(OUT) $(SFML)

clean:
	rm -f $(OUT)

run: all
	./$(OUT)

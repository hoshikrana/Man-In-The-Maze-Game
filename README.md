# Man in the Maze 🧩

A high-performance maze navigation game built with **C++** and **SFML**. This project demonstrates core Data Structures and Algorithms (DSA) concepts through an interactive and visually polished experience.

---

## 🏗️ Project Structure

| File / Directory | Description |
| :--- | :--- |
| **`main.cpp`** | Entry point of the application; initializes and starts the game loop. |
| **`Game.cpp` / `.h`** | Core orchestration; handles SFML rendering, input events, and the game loop. |
| **`Maze.cpp` / `.h`** | Maze logic; handles grid generation using the DFS algorithm. |
| **`Player.cpp` / `.h`** | Player logic; handles movement, collision detection, and position tracking. |
| **`CMakeLists.txt`** | Build configuration for CMake (cross-platform). |
| **`Makefile`** | Alternative build script for Linux/macOS. |
| **`.dist/`** | Deployment assets and pre-built binaries. |
| **`openal32.dll`...** | Necessary SFML runtime libraries for Windows. |

---

## 🛠️ Installation

### 1. Prerequisites
You need a C++ compiler (GCC/Clang/MSVC) and the **SFML 2.5+** library installed.

- **Windows**:
  1. Download SFML (GCC or MSVC version) from [sfml-dev.org](https://www.sfml-dev.org/download.php).
  2. Extract it and set the environment variable `SFML_DIR` to the SFML folder.
- **Linux (Ubuntu/Debian)**:
  ```bash
  sudo apt update && sudo apt install libsfml-dev
  ```
- **macOS**:
  ```bash
  brew install sfml
  ```

### 2. Building the Project

#### Option A: Using CMake (Recommended)
```bash
mkdir build && cd build
cmake ..
cmake --build . --config Release
```

#### Option B: Using Makefile (Linux/macOS only)
```bash
make
```

---

## 🚀 How to Run

### Windows (Direct)
Simply double-click **`ManInTheMaze.exe`**. Ensure all `.dll` files are in the same directory.

### From Command Line
```bash
./ManInTheMaze [width] [height] [cellSize] [seed]
```
*Example:* `./ManInTheMaze 25 25 30 12345`

---

## 🕹️ Controls

| Key | Action |
| :--- | :--- |
| **`W`** / **`↑`** | Move Up |
| **`S`** / **`↓`** | Move Down |
| **`A`** / **`←`** | Move Left |
| **`D`** / **`→`** | Move Right |
| **`R`** | Restart with a New Maze (after winning) |
| **`Esc`** | Exit Game |

---

## 🧠 Technical Highlights

### Maze Generation: DFS with Backtracking
The maze is generated using a **Depth-First Search (DFS)** algorithm, ensuring a "perfect" maze (no loops, exactly one path between any two points).

1. **Initialization**: Create a grid of cells, all with four walls.
2. **Recursive Carving**:
   - Pick a random neighbor that hasn't been visited.
   - Remove the wall between the current cell and the neighbor.
   - Move to the neighbor and repeat.
3. **Backtracking**: If no neighbors are available, backtrack to the previous cell until an unvisited neighbor is found.

### Performance & Complexity
- **Generation Time**: $O(N \times M)$ - processes each cell once.
- **Space Complexity**: $O(N \times M)$ - stores the grid and recursion stack.
- **Collision Detection**: $O(1)$ - direct bit-flag checks for walls.

---

## 🎨 Interface Legend

| Element | Color |
| :--- | :--- |
| **Walls** | Dark Navy |
| **Path** | Soft Lavender |
| **Player** | Gold Circle |
| **Exit** | Emerald Green |

---

## 📜 License
This project is for educational purposes. Feel free to use and modify it!

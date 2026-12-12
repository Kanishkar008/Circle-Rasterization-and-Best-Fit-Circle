# Circle Rasterization and Best-Fit Circle

This repository contains two C++ projects developed using OpenGL and FreeGLUT. Both projects work with a 20×20 grid and demonstrate circle-related algorithms.

## Projects

### 1. Circle Rasterization

**Folder:** `Problem1_CircleRasterization`

This project demonstrates circle rasterization on a 20×20 grid.

- Draw a circle by holding and dragging the left mouse button.
- The starting position is used as the circle's center.
- Grid points close to the circle boundary are highlighted in blue.
- After releasing the mouse, inner and outer red circles are displayed based on the minimum and maximum distances of the selected grid points.
- Drawing a new circle clears the previous selection.

### 2. Best-Fit Circle

**Folder:** `Problem2_BestFitCircle`

This project finds a best-fit circle from user-selected points on a 20×20 grid.

- Click grid points to select or deselect them.
- Press `G` to calculate the best-fit circle.
- Uses the algebraic least-squares method to estimate the circle parameters.
- Solves the resulting 3×3 system using Gaussian elimination with scaled partial pivoting.
- Displays the fitted circle in red.
- Handles invalid selections such as insufficient or collinear points.

## Technologies Used

- C++
- OpenGL
- FreeGLUT
- Gaussian Elimination
- Least-Squares Method

## Requirements

- C++ compiler (GCC or compatible compiler)
- OpenGL
- GLU
- FreeGLUT

## How to Compile and Run

Open a terminal inside the required project folder.

**Compile:**

```bash
g++ main.cpp Canvas.cpp MyCanvas.cpp -o Assignment.exe -lfreeglut -lglu32 -lopengl32 -lgdi32 -lwinmm
```

**Run:**

```bash
./Assignment.exe
```

Repeat these steps separately for each project.

## Controls

| Action | Circle Rasterization | Best-Fit Circle |
|---|---|---|
| Left mouse button | Draw circle | Select/deselect points |
| G | — | Calculate best-fit circle |
| C | — | Clear selected points |
| ESC | Exit | Exit |

## Repository Structure

```text
Circle-Rasterization-and-Best-Fit-Circle/
│
├── Problem1_CircleRasterization/
│   ├── main.cpp
│   ├── Canvas.cpp
│   ├── Canvas.h
│   ├── MyCanvas.cpp
│   ├── MyCanvas.h
│   └── README.md
│
├── Problem2_BestFitCircle/
│   ├── main.cpp
│   ├── Canvas.cpp
│   ├── Canvas.h
│   ├── MyCanvas.cpp
│   ├── MyCanvas.h
│   └── README.md
│
└── .gitignore
```

## Author

**Kanishkar P**

GitHub: [Kanishkar008](https://github.com/Kanishkar008)

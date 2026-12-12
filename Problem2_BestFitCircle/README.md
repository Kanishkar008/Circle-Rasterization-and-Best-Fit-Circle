# Problem 2 – Best-Fit Circle

## About the Project

This project is about finding a best-fit circle using selected points from a 20 × 20 grid.

The user can select different points on the grid, and the program calculates a circle that best fits those points. I used C++ with OpenGL and FreeGLUT for the implementation.

## How It Works

1. First, a 20 × 20 grid of points is displayed.
2. I click on the grid points to select them.
3. Selected points are highlighted in blue.
4. Clicking an already selected point will remove its selection.
5. After selecting the points, I press the G key to calculate the best-fit circle.
6. The program uses the least-squares method to calculate the circle's center and radius.
7. The calculated circle is displayed in red.
8. If the selected points cannot form a valid circle, the program displays a message instead.

I can also clear all selected points and the fitted circle by pressing the C key.

## Algorithm Used

I used the algebraic least-squares method for circle fitting.

The circle equation is:

x² + y² + Ax + By + C = 0

I calculate the required sums from the selected points and build a 3 × 3 system of linear equations.

I solve this system using Gaussian elimination with scaled partial pivoting. From the calculated values, I find the center and radius of the circle.

## Technologies Used

- C++
- OpenGL
- FreeGLUT

## Controls

- Left mouse click – Select or deselect a grid point.
- G – Calculate the best-fit circle.
- C – Clear all selected points and the circle.
- ESC – Close the application.

## How to Compile

I used MSYS2 UCRT64 to compile the program.

```bash
g++ main.cpp Canvas.cpp MyCanvas.cpp -o Assignment.exe -lfreeglut -lglu32 -lopengl32 -lgdi32 -lwinmm
```

## How to Run

```bash
./Assignment.exe
```

## Required Libraries

- FreeGLUT
- OpenGL
- GLU
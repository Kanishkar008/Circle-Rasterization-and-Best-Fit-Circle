# Assignment 1 – Circle Rasterization

## About the Project

This project is about drawing a circle on a 20 × 20 grid and finding the grid points that are close to the circle's boundary.

I used C++ with OpenGL and FreeGLUT to create the window and handle mouse events.

## How It Works

1. First, a 20 × 20 grid of points is displayed.
2. I press and hold the left mouse button to start drawing a circle.
3. The starting position is taken as the center of the circle.
4. As I move the mouse, the radius of the circle is updated.
5. When I release the mouse button, the program checks the distance between each grid point and the circle's center.
6. The points that are close to the circle's boundary are highlighted in blue.
7. The program finds the minimum and maximum distances from the center among the selected points.
8. Two red circles are drawn using these distances.

When I draw a new circle, the previously selected points are cleared.

## Technologies Used

- C++
- OpenGL
- FreeGLUT

## Controls

- Hold and drag the left mouse button – Draw a circle.
- Release the left mouse button – Find the grid points.
- Press ESC – Close the application.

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
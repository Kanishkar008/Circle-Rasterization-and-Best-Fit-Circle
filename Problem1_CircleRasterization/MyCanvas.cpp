#include "MyCanvas.h"
#include <iostream>
#include <cmath>
#include <algorithm>

MyCanvas::MyCanvas()
{
}

MyCanvas::~MyCanvas()
{
}

void MyCanvas::display()
{
    clear();

    const int rows = 20;
    const int cols = 20;

    const float spacingX = _width / 21.0f;
    const float spacingY = _height / 21.0f;

    // Draw the 20 x 20 grid
    for (int row = 0; row < rows; row++)
    {
        for (int col = 0; col < cols; col++)
        {
            int x = static_cast<int>((col + 1) * spacingX);
            int y = static_cast<int>((row + 1) * spacingY);

            if (selectedPoints[row][col])
            {
                drawPoint(x, y, 0, 0, 255);
            }
            else
            {
                drawPoint(x, y, 127, 127, 127);
            }
        }
    }

    // Draw the original circle in thick blue while dragging
    if (isDragging)
    {
        glLineWidth(3.0f);

        drawCircle(
            centerX,
            centerY,
            static_cast<GLuint>(radius),
            0, 0, 255
        );

        glLineWidth(1.3f);
    }

    // Draw inner and outer circles in thin red after release
    // Only when representative grid points have been found
    if (hasCircle && outerRadius > 0.0f)
    {
        glLineWidth(1.0f);

        // Inner circle
        drawCircle(
            centerX,
            centerY,
            static_cast<GLuint>(innerRadius),
            255, 0, 0
        );

        // Outer circle
        drawCircle(
            centerX,
            centerY,
            static_cast<GLuint>(outerRadius),
            255, 0, 0
        );

        glLineWidth(1.3f);
    }

    swapBuffers();
}

void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON)
    {
        if (state == GLUT_DOWN)
        {
            // Start a new circle
            centerX = x;
            centerY = y;

            isDragging = true;
            hasCircle = false;
            radius = 0.0f;

            // Reset inner and outer radii
            innerRadius = 0.0f;
            outerRadius = 0.0f;

            // Clear points selected by the previous circle
            for (int row = 0; row < 20; row++)
            {
                for (int col = 0; col < 20; col++)
                {
                    selectedPoints[row][col] = false;
                }
            }
        }
        else if (state == GLUT_UP && isDragging)
        {
            // Stop drawing
            isDragging = false;

            // Complete the circle only if radius is greater than zero
            if (radius > 0.0f)
            {
                hasCircle = true;

                // Identify grid points near the circumference
                rasterizeCircle();
            }
            else
            {
                hasCircle = false;
            }
        }
    }

    refresh();
}

void MyCanvas::onMouseMotion(int x, int y)
{
    if (isDragging)
    {
        int dx = x - centerX;
        int dy = y - centerY;

        radius = std::sqrt(
            static_cast<float>(dx * dx + dy * dy)
        );

        refresh();
    }
}

void MyCanvas::onKeyboard(unsigned char key, int x, int y)
{
    // Process keyboard events.
    switch (key) {
    case 27: // ESC
        exit(0);
        break;
    default:
        break;
    }
    refresh();
}

void MyCanvas::rasterizeCircle()
{
    const int rows = 20;
    const int cols = 20;

    const float spacingX = _width / 21.0f;
    const float spacingY = _height / 21.0f;

    const float tolerance = 0.6f * std::min(spacingX, spacingY);

    bool foundPoint = false;

    // Reset inner and outer radii
    innerRadius = 0.0f;
    outerRadius = 0.0f;

    for (int row = 0; row < rows; row++)
    {
        for (int col = 0; col < cols; col++)
        {
            int x = static_cast<int>((col + 1) * spacingX);
            int y = static_cast<int>((row + 1) * spacingY);

            float dx = x - centerX;
            float dy = y - centerY;

            float distance = std::sqrt(dx * dx + dy * dy);

            float error = std::abs(distance - radius);

            selectedPoints[row][col] = (error <= tolerance);

            if (selectedPoints[row][col])
            {
                if (!foundPoint)
                {
                    innerRadius = distance;
                    outerRadius = distance;
                    foundPoint = true;
                }
                else
                {
                    innerRadius = std::min(innerRadius, distance);
                    outerRadius = std::max(outerRadius, distance);
                }
            }
        }
    }
}
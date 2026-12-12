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

    // Draw the calculated best-fit circle
    if (hasFittedCircle)
    {
        glLineWidth(2.0f);

        drawCircle(
            static_cast<int>(fittedCenterX),
            static_cast<int>(fittedCenterY),
            static_cast<GLuint>(fittedRadius),
            255, 0, 0
        );

        glLineWidth(1.0f);
    }

    swapBuffers();
}

void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
    {
        const float spacingX = _width / 21.0f;
        const float spacingY = _height / 21.0f;

        float minDistance = 15.0f;
        int selectedRow = -1;
        int selectedCol = -1;

        // Find the nearest grid point
        for (int row = 0; row < 20; row++)
        {
            for (int col = 0; col < 20; col++)
            {
                int pointX = static_cast<int>((col + 1) * spacingX);
                int pointY = static_cast<int>((row + 1) * spacingY);

                float dx = x - pointX;
                float dy = y - pointY;

                float distance = std::sqrt(dx * dx + dy * dy);

                if (distance < minDistance)
                {
                    minDistance = distance;
                    selectedRow = row;
                    selectedCol = col;
                }
            }
        }

        // Toggle the selected point
        if (selectedRow != -1 && selectedCol != -1)
        {
            selectedPoints[selectedRow][selectedCol] =
                !selectedPoints[selectedRow][selectedCol];

            // Remove previous fitted circle when points change
            hasFittedCircle = false;
        }
    }

    refresh();
}

void MyCanvas::onMouseMotion(int x, int y)
{
}


void MyCanvas::onKeyboard(unsigned char key, int x, int y)
{
    switch (key)
    {
    case 'g':
    case 'G':
        // Calculate the best-fit circle
        if (calculateBestFitCircle())
        {
            hasFittedCircle = true;
            std::cout << "Best-fit circle calculated successfully." << std::endl;
        }
        else
        {
            hasFittedCircle = false;
            std::cout << "Select at least 3 suitable points." << std::endl;
        }
        break;

    case 'c':
    case 'C':
        // Clear all selected points
        for (int row = 0; row < 20; row++)
        {
            for (int col = 0; col < 20; col++)
            {
                selectedPoints[row][col] = false;
            }
        }

        // Clear the fitted circle
        hasFittedCircle = false;
        fittedCenterX = 0.0f;
        fittedCenterY = 0.0f;
        fittedRadius = 0.0f;

        std::cout << "All points cleared." << std::endl;
        break;

    case 27:
        exit(0);
        break;

    default:
        break;
    }

    refresh();
}

bool MyCanvas::solveLinearSystem(float matrix[3][4], float result[3])
{
    const int n = 3;
    float rowScale[3] = {};

    // Calculate and preserve the original scale of each row
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            rowScale[i] = std::max(
                rowScale[i],
                std::abs(matrix[i][j])
            );
        }

        if (rowScale[i] == 0.0f)
        {
            return false;
        }
    }

    // Gaussian elimination with scaled partial pivoting
    for (int i = 0; i < n; i++)
    {
        int pivotRow = i;
        float largestRatio = 0.0f;

        for (int j = i; j < n; j++)
        {
            float ratio =
                std::abs(matrix[j][i]) / rowScale[j];

            if (ratio > largestRatio)
            {
                largestRatio = ratio;
                pivotRow = j;
            }
        }

        // Reject singular or nearly singular matrices
        if (largestRatio < 1e-6f)
        {
            return false;
        }

        // Swap rows
        for (int k = 0; k <= n; k++)
        {
            std::swap(matrix[i][k], matrix[pivotRow][k]);
        }

        std::swap(rowScale[i], rowScale[pivotRow]);

        // Eliminate lower rows
        for (int j = i + 1; j < n; j++)
        {
            float factor = matrix[j][i] / matrix[i][i];

            for (int k = i; k <= n; k++)
            {
                matrix[j][k] -= factor * matrix[i][k];
            }
        }
    }

    // Back substitution
    for (int i = n - 1; i >= 0; i--)
    {
        result[i] = matrix[i][n];

        for (int j = i + 1; j < n; j++)
        {
            result[i] -= matrix[i][j] * result[j];
        }

        result[i] /= matrix[i][i];

        if (!std::isfinite(result[i]))
        {
            return false;
        }
    }

    return true;
}
bool MyCanvas::calculateBestFitCircle()
{
    float sumX = 0.0f;
    float sumY = 0.0f;
    float sumX2 = 0.0f;
    float sumY2 = 0.0f;
    float sumXY = 0.0f;
    float sumX3 = 0.0f;
    float sumY3 = 0.0f;
    float sumX2Y = 0.0f;
    float sumXY2 = 0.0f;

    int count = 0;

    const float spacingX = _width / 21.0f;
    const float spacingY = _height / 21.0f;

    // Collect selected grid points and calculate required sums
    for (int row = 0; row < 20; row++)
    {
        for (int col = 0; col < 20; col++)
        {
            if (selectedPoints[row][col])
            {
                float x = (col + 1) * spacingX;
                float y = (row + 1) * spacingY;

                float x2 = x * x;
                float y2 = y * y;

                sumX += x;
                sumY += y;
                sumX2 += x2;
                sumY2 += y2;
                sumXY += x * y;
                sumX3 += x2 * x;
                sumY3 += y2 * y;
                sumX2Y += x2 * y;
                sumXY2 += x * y2;

                count++;
            }
        }
    }

    // At least three points are required
    if (count < 3)
    {
        return false;
    }

    // Build the augmented 3x4 normal-equation matrix
    float matrix[3][4] =
    {
        {sumX2, sumXY, sumX, -(sumX3 + sumXY2)},
        {sumXY, sumY2, sumY, -(sumX2Y + sumY3)},
        {sumX,  sumY,  static_cast<float>(count),
         -(sumX2 + sumY2)}
    };

    float result[3] = {};

    if (!solveLinearSystem(matrix, result))
    {
        return false;
    }

    float A = result[0];
    float B = result[1];
    float C = result[2];

    float centerX = -A / 2.0f;
    float centerY = -B / 2.0f;

    float radiusSquared =
        (A * A + B * B) / 4.0f - C;

    if (radiusSquared <= 0.0f || !std::isfinite(radiusSquared))
    {
        return false;
    }

    float radius = std::sqrt(radiusSquared);

    if (!std::isfinite(centerX) ||
        !std::isfinite(centerY) ||
        !std::isfinite(radius))
    {
        return false;
    }

    fittedCenterX = centerX;
    fittedCenterY = centerY;
    fittedRadius = radius;

    return true;
}
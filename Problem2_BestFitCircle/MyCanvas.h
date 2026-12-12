#ifndef MyCanvas_h
#define MyCanvas_h

#include "Canvas.h"

class MyCanvas : public Canvas
{
public:
    MyCanvas();
    virtual ~MyCanvas();
    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;
    void onMouseMotion(int x, int y) override;
private:
    // Store selection state of 20 x 20 grid points
    bool selectedPoints[20][20] = {};

    // Best-fit circle properties
    bool hasFittedCircle = false;
    float fittedCenterX = 0.0f;
    float fittedCenterY = 0.0f;
    float fittedRadius = 0.0f;

    // Circle fitting algorithm
    bool calculateBestFitCircle();
    bool solveLinearSystem(float matrix[3][4], float result[3]);
};

#endif // MyCanvas_h

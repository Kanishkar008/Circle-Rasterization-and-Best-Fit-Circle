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
    bool isDragging = false;

    int centerX = 0;
    int centerY = 0;
    float radius = 0.0f;
    float innerRadius = 0.0f;
    float outerRadius = 0.0f;
    bool hasCircle = false;
    bool selectedPoints[20][20] = {};

    void rasterizeCircle();
};

#endif // MyCanvas_h

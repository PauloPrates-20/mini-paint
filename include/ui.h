#ifndef _UI_H_
#define _UI_H_

#include <raylib.h>

typedef struct Pixel {
    Rectangle rec;
    Color color;
    bool blank;
} Pixel;

typedef struct Canvas {
    int w;
    int h;
    Pixel **pixels;
} Canvas;

extern Canvas canvas;

void DrawToolbar();
void DrawCanvas();
void InitCanvas(int w, int h);
void InitToolbar();

#endif // _UI_H_
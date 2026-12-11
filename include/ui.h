#ifndef _UI_H_
#define _UI_H_

typedef struct Canvas {
    int w;
    int h;
    Color **pixels;
} Canvas;

extern Canvas canvas;

void DrawToolbar();
void DrawCanvas();
void InitCanvas(int w, int h);

#endif // _UI_H_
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

typedef struct ToolIcon {
    Texture2D sprite;
    Rectangle rec;
} ToolIcon;

extern Canvas canvas;
extern ToolIcon brush_tool;
extern ToolIcon eraser_tool;

void DrawToolbar();
void DrawCanvas();
void InitCanvas(int w, int h);
void InitToolbar();
void UpdateMousePointer();

#endif // _UI_H_
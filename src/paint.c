#include "ui.h"
#include "paint.h"
#include "defs.h"

Tools tool = BRUSH;

void ChangeTool() {
    if(IsKeyPressed(BRUSH)) {
        tool = BRUSH;
    } else if(IsKeyPressed(ERASER)) {
        tool = ERASER;
    }
}

void SelectTool() {
    Vector2 mouse = GetMousePosition();
    if(CheckCollisionPointRec(mouse, brush_tool.rec)) {
        tool = BRUSH;
    } else if(CheckCollisionPointRec(mouse, eraser_tool.rec)) {
        tool = ERASER;
    }
}

void Paint() {
    Vector2 mouse = GetMousePosition(); 

    for(int i = 0; i < canvas.h; i++) {
        for(int j = 0; j < canvas.w; j++) {
            Pixel *pixel = &canvas.pixels[i][j];
            if(CheckCollisionPointRec(mouse, pixel->rec)) {
                pixel->color = (tool == BRUSH)? BLACK : RAYWHITE;
                pixel->blank = (tool == BRUSH)? false : true;
            }
        }
    }
}
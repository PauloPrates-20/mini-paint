#include <raylib.h>
#include "defs.h"
#include "ui.h"
#include <stdlib.h>

Canvas canvas = {0};

static bool CheckHover(Rectangle pixel) {
    Vector2 mouse = GetMousePosition();

    return CheckCollisionPointRec(mouse, pixel);
}

void InitCanvas(int w, int h) {
    canvas.w = w;
    canvas.h = h;
    canvas.pixels = malloc(sizeof(Pixel *)*h);

    int rec_w = CANVAS_WIDTH/canvas.w;
    int rec_h = CANVAS_HEIGHT/canvas.h;

    for(int i = 0; i < h; i++) {
        canvas.pixels[i] = malloc(sizeof(Pixel)*w);

        for(int j = 0; j < w; j++) {
            Pixel pixel = {(Rectangle){j*rec_w + TOOLBAR_WIDTH, i*rec_h, rec_w, rec_h}, RAYWHITE, true};
            canvas.pixels[i][j] = pixel;
        }
    }
}

void DrawToolbar() {
    DrawLine(TOOLBAR_WIDTH, 0, TOOLBAR_WIDTH, TOOLBAR_HEIGHT, BLACK);
    DrawLine(TOOLBAR_WIDTH, CANVAS_HEIGHT, WINDOW_WIDTH, CANVAS_HEIGHT, BLACK);
    DrawText(TextFormat("Tool: %s", (tool == BRUSH)? "Brush" : "Eraser"), TOOLBAR_WIDTH + 10, CANVAS_HEIGHT + 10, 25, BLACK);
}

void DrawCanvas() {
    for(int i = 0; i < canvas.h; i++) {
        for(int j = 0; j < canvas.w; j++) {
            Pixel pixel = canvas.pixels[i][j];
            if(CheckHover(pixel.rec)) {
                if((pixel.blank && tool == BRUSH) || (!pixel.blank && tool == ERASER)) {
                    pixel.color = (Color){55, 55, 55, 127};
                }
            }
            DrawRectangleRec(pixel.rec, pixel.color);
        }
    }
}
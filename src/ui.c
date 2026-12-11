#include <raylib.h>
#include "defs.h"
#include "ui.h"
#include <stdlib.h>

Canvas canvas = {0};

void InitCanvas(int w, int h) {
    canvas.w = w;
    canvas.h = h;
    canvas.pixels = malloc(sizeof(Color *)*h);

    for(int i = 0; i < h; i++) {
        canvas.pixels[i] = malloc(sizeof(Color)*w);

        for(int j = 0; j < w; j++) {
            canvas.pixels[i][j] = RAYWHITE;
        }
    }
}

void DrawToolbar() {
    DrawLine(TOOLBAR_WIDTH, 0, TOOLBAR_WIDTH, TOOLBAR_HEIGHT, BLACK);
}

void DrawCanvas() {
    int rec_w = CANVAS_WIDTH/canvas.w;
    int rec_h = CANVAS_HEIGHT/canvas.h;

    for(int i = 0; i < canvas.h; i++) {
        for(int j = 0; j < canvas.w; j++) {
            DrawRectangle(j*rec_w + TOOLBAR_WIDTH, i*rec_h, rec_w, rec_h, canvas.pixels[i][j]);
        }
    }
}
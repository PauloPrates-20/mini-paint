#include <stdlib.h>
#include <raylib.h>
#include "defs.h"
#include "ui.h"

int main(void) {
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, WINDOW_TITLE);
    SetTargetFPS(60);
    InitCanvas(10, 10);

    while(!WindowShouldClose()) {
        BeginDrawing();
            ClearBackground(RAYWHITE);
            DrawToolbar();
            DrawCanvas();
        EndDrawing();
    }

    CloseWindow();
    return EXIT_SUCCESS;
}
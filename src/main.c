#include <stdlib.h>
#include <raylib.h>
#include "defs.h"
#include "ui.h"
#include "paint.h"

int main(void) {
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, WINDOW_TITLE);
    SetTargetFPS(60);
    InitToolbar();
    InitCanvas(16, 16);

    while(!WindowShouldClose()) {
        // Update
        if(GetKeyPressed()) {
            ChangeTool();
        }

        if(IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
            SelectTool();
            Paint();
        }

        UpdateMousePointer();

        // Draw
        BeginDrawing();
            ClearBackground(RAYWHITE);
            DrawToolbar();
            DrawCanvas();
        EndDrawing();
    }

    CloseWindow();
    return EXIT_SUCCESS;
}
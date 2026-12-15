#include <stdlib.h>
#include <raylib.h>
#include <stdint.h>
#include "defs.h"
#include "ui.h"
#include "paint.h"
#include "fs.h"

States state = DRAWING;
uint8_t written = 0;
char fileName[FILE_NAME_MAX + 4] = "\0";

int main(void) {
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, WINDOW_TITLE);
    SetTargetFPS(60);
    InitToolbar();
    InitCanvas(16, 16);

    while(!WindowShouldClose()) {
        // Update
        if(state == DRAWING) {
            if(GetKeyPressed()) {
                ChangeTool();
            }
    
            if(IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
                SelectTool();
                Paint();
            }
    
            if(IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_S)) {
                state = SAVING;
            }
    
            UpdateMousePointer();
        } else if(state == SAVING) {
            KeyboardKey key = GetKeyPressed();
            if(key >= KEY_A && key <= KEY_Z && written < FILE_NAME_MAX) {
                fileName[written] = key;
                fileName[written + 1] = '\0';
                written++;
            } else if(key == KEY_BACKSPACE && written > 0) {
                fileName[--written] = '\0';
            } else if(key == KEY_ENTER || key == KEY_KP_ENTER) {
                SaveDrawing(fileName);
                written = 0;
                fileName[0] = '\0';
                state = DRAWING;
            }
        }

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
#include <raylib.h>
#include "defs.h"
#include "ui.h"
#include <stdlib.h>

Canvas canvas = {0};
ToolIcon brush_tool = {0};
ToolIcon eraser_tool = {0};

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

void InitToolbar() {
    Image img = LoadImage("assets/pencil.png");
    brush_tool.sprite = LoadTextureFromImage(img);
    brush_tool.rec = (Rectangle){0, 0, TARGET_SPRITE_SIZE_PX, TARGET_SPRITE_SIZE_PX};
    UnloadImage(img);

    img = LoadImage("assets/eraser.png");
    eraser_tool.sprite = LoadTextureFromImage(img);
    eraser_tool.rec = (Rectangle){0, TARGET_SPRITE_SIZE_PX, TARGET_SPRITE_SIZE_PX, TARGET_SPRITE_SIZE_PX};
    UnloadImage(img);
}

void DrawToolbar() {
    // Toolbar
    DrawLine(TOOLBAR_WIDTH, 0, TOOLBAR_WIDTH, TOOLBAR_HEIGHT, BLACK);
    float icon_scale = (float)(TARGET_SPRITE_SIZE_PX)/(SPRITE_SIZE_PX);
    DrawTextureEx(brush_tool.sprite, (Vector2){brush_tool.rec.x, brush_tool.rec.y}, 0.0f, icon_scale, WHITE);
    DrawTextureEx(eraser_tool.sprite, (Vector2){eraser_tool.rec.x, eraser_tool.rec.y}, 0.0f, icon_scale, WHITE);
    
    // Tool text
    DrawLine(TOOLBAR_WIDTH, CANVAS_HEIGHT, WINDOW_WIDTH, CANVAS_HEIGHT, BLACK);
    if(state == DRAWING) {
        DrawText(TextFormat("Tool: %s", (tool == BRUSH)? "Brush" : "Eraser"), TOOLBAR_WIDTH + 10, CANVAS_HEIGHT + 10, 25, BLACK);
    } else {
        DrawText("File: ", TOOLBAR_WIDTH + 10, CANVAS_HEIGHT + 10, 25, BLACK);
        DrawText(TextFormat("%s", fileName), TOOLBAR_WIDTH + 64, CANVAS_HEIGHT + 10, 25, BLACK);
    }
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

void UpdateMousePointer() {
    Vector2 mouse = GetMousePosition();
    if(CheckCollisionPointRec(mouse, brush_tool.rec) || CheckCollisionPointRec(mouse, eraser_tool.rec)) {
        SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
        return;
    }

    SetMouseCursor(MOUSE_CURSOR_DEFAULT);
}
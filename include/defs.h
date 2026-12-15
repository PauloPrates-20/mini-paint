#ifndef _DEFS_H_
#define _DEFS_H_

#include <raylib.h>

#define WINDOW_TITLE ((const char*)"Mini Paint")
#define WINDOW_WIDTH ((int)640)
#define WINDOW_HEIGHT WINDOW_WIDTH
#define TOOLBAR_WIDTH ((int)40)
#define TOOLBAR_HEIGHT WINDOW_HEIGHT
#define CANVAS_WIDTH (WINDOW_WIDTH - TOOLBAR_WIDTH)
#define CANVAS_HEIGHT (WINDOW_HEIGHT - TOOLBAR_WIDTH)

#define SPRITE_SIZE_PX ((int)20)
#define TARGET_SPRITE_SIZE_PX ((int)40)

#define FILE_NAME_MAX ((int)16)

typedef enum Tools {
    BRUSH = KEY_B,
    ERASER = KEY_E,
    TOOL_COUNT = 2,
} Tools;

typedef enum States {
    DRAWING,
    SAVING,
} States;

extern Tools tool;
extern States state;
extern char fileName[FILE_NAME_MAX + 5];

#endif // _DEFS_H_
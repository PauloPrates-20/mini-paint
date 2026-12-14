#include "fs.h"
#include "ui.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>

void SaveDrawing(char *fileName) {
    strcat(fileName, ".png");
    printf("[INFO] File name: %s\n", fileName);
}
#ifndef SCREEN_H
#define SCREEN_H

#include "editor.h"

#define SCREEN_ROWS 24
#define SCREEN_COLS 100
#define SCREEN_TEXT_ROWS (SCREEN_ROWS - 2)


void screen_render(Editor *ed);

#endif 
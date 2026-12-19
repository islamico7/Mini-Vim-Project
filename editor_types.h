#ifndef EDITOR_TYPES_H
#define EDITOR_TYPES_H

typedef enum {
    MODE_NORMAL,
    MODE_INSERT,
    MODE_COMMAND,
} Mode;
typedef struct {
    int row;
    int col;
    int desired_col;
} Cursor;
#endif 
#ifndef CURSOR_H
#define CURSOR_H

#include "editor_types.h"
#include "buffer.h"

int cursor_max_col(const Buffer *buf,int row,Mode mode);//return the maximum col for the cursor

void cursor_set_col(Cursor *cur, int col);

void cursor_clamp(Cursor *cur, const Buffer *buf, Mode mode);



//4 functions responsible for the movement of the cursor
void cursor_move_down(Cursor *cur, const Buffer *buf, Mode mode);
void cursor_move_up(Cursor *cur, const Buffer *buf, Mode mode);
void cursor_move_left(Cursor *cur);
void cursor_move_right(Cursor *cur, const Buffer *buf, Mode mode);

#endif 
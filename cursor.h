#ifndef CURSOR_H
#define CURSOR_H

#include "editor_types.h"
#include "buffer.h"

#define CURSOR_END_OF_LINE 1000000 //a large number to represent the end of line

int cursor_max_col(const Buffer *buf,int row,Mode mode);//return the maximum col for the cursor

void cursor_set_col(Cursor *cur, int col);

void cursor_clamp(Cursor *cur, const Buffer *buf, Mode mode);



//4 functions responsible for the movement of the cursor
void cursor_move_down(Cursor *cur, const Buffer *buf, Mode mode);
void cursor_move_up(Cursor *cur, const Buffer *buf, Mode mode);
void cursor_move_left(Cursor *cur);
void cursor_move_right(Cursor *cur, const Buffer *buf, Mode mode);

//bonus functions
void cursor_move_line_start(Cursor *cur);//0
void cursor_move_line_end(Cursor *cur, const Buffer *buf);//$
int cursor_first_non_blank_col(const Buffer *buf, int row);
void cursor_move_to_first_non_blank(Cursor *cur, const Buffer *buf, Mode mode, int row);//gg,G
void cursor_move_word_forward(Cursor *cur, const Buffer *buf);//w
void cursor_move_word_backward(Cursor *cur, const Buffer *buf);//b
#endif 
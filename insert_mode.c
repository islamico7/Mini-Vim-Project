#include "insert_mode.h"

#include "cursor.h"
#include "vim_io.h"

void insert_mode_enter(Editor *ed) {
    ed->mode = MODE_INSERT;
}

void insert_mode_leave(Editor *ed) {
    editor_end_change(ed);
    ed->mode = MODE_NORMAL;
    cursor_move_left(&ed->cursor);
    cursor_set_col(&ed->cursor, ed->cursor.col);
}

void insert_mode_handle_key(Editor *ed, int key) {
    int row = ed->cursor.row;
    int col = ed->cursor.col;

    if (key == VIM_KEY_ESC) {
        insert_mode_leave(ed);
    } else if (key >= 32 && key <= 126) {
        if (editor_begin_change(ed) && buffer_insert_char(&ed->buffer, row, col, (char)key)) {
            cursor_set_col(&ed->cursor, col + 1);
        } else {
            editor_set_message(ed, "Out of memory");
        }
    } else if (key == VIM_KEY_ENTER) {
        if (editor_begin_change(ed) && buffer_split_line(&ed->buffer, row, col)) {
            ed->cursor.row = row + 1;
            cursor_set_col(&ed->cursor, 0);
        } else {
            editor_set_message(ed, "Out of memory");
        }
    } else if (key == VIM_KEY_BACKSPACE && col > 0) {
        if (editor_begin_change(ed) && buffer_delete_char(&ed->buffer, row, col - 1)) {
            cursor_set_col(&ed->cursor, col - 1);
        } else {
            editor_set_message(ed, "Out of memory");
        }
    } else if (key == VIM_KEY_BACKSPACE && row > 0) {
        int prev_len = buffer_line_length(&ed->buffer, row - 1);
        if (editor_begin_change(ed) && buffer_join_with_next(&ed->buffer, row - 1)) {
            ed->cursor.row = row - 1;
            cursor_set_col(&ed->cursor, prev_len);
        } else {
            editor_set_message(ed, "Out of memory");
        }
    } else if (key ==VIM_KEY_LEFT){
        cursor_move_left(&ed->cursor);
    } else if (key ==VIM_KEY_DOWN){
        cursor_move_down(&ed->cursor, &ed->buffer,MODE_INSERT);
    } else if (key ==VIM_KEY_UP){
       cursor_move_up(&ed->cursor, &ed->buffer, MODE_INSERT);
    } else if (key ==VIM_KEY_RIGHT){
        cursor_move_right(&ed->cursor, &ed->buffer, MODE_INSERT);
    } 
    
}
#include "normal_mode.h"
#include "command_mode.h"
#include "cursor.h"
#include "insert_mode.h"
#include "vim_io.h"
#include<stdlib.h>
#include<string.h>

void normal_delete_char(Editor *ed) {
    int row = ed->cursor.row;

    if (buffer_line_length(&ed->buffer, row) == 0) {
        cursor_set_col(&ed->cursor, ed->cursor.col);
        return;
    }
    if (editor_begin_change(ed) && buffer_delete_char(&ed->buffer, row, ed->cursor.col)) {
        cursor_clamp(&ed->cursor, &ed->buffer, MODE_NORMAL);
        cursor_set_col(&ed->cursor, ed->cursor.col);
    } else {
        editor_set_message(ed, "Out of memory");
    }
    editor_end_change(ed);
}

void normal_cursor_to_first_nonblank(Editor *ed) {
    cursor_clamp(&ed->cursor, &ed->buffer, MODE_NORMAL);

    const char *text = buffer_line_text(&ed->buffer, ed->cursor.row);
    int last = buffer_line_length(&ed->buffer, ed->cursor.row) - 1;
    int col = 0;

    while (col < last && text[col] == ' ') {
        col++;
    }
    cursor_set_col(&ed->cursor, col);
}

void normal_delete_line(Editor *ed) {
    if (buffer_line_count(&ed->buffer) == 1 && buffer_line_length(&ed->buffer,ed->cursor.row) == 0)
    {
        return;
    }
    if (ed->cursor.col > cursor_first_non_blank_col(&ed->buffer, ed->cursor.row))
    {
        cursor_set_col(&ed->cursor,cursor_first_non_blank_col(&ed->buffer, ed->cursor.row));
    }
    
    if (editor_begin_change(ed) && buffer_delete_line(&ed->buffer, ed->cursor.row)) {
        normal_cursor_to_first_nonblank(ed);
    } else {
        editor_set_message(ed, "Out of memory");
    }
    editor_end_change(ed);
}

void normal_open_line(Editor *ed, int row) { //o,O
    if (editor_begin_change(ed) && buffer_insert_empty_line(&ed->buffer, row)) {
        ed->cursor.row = row;
        cursor_set_col(&ed->cursor, 0);
        insert_mode_enter(ed);
    } else {
        editor_set_message(ed, "Out of memory");
        editor_end_change(ed);
    }
}

void normal_undo(Editor *ed) {
    HistoryStatus status = history_undo(&ed->history, &ed->buffer, &ed->cursor);

    if (status == HISTORY_OK) {
        cursor_clamp(&ed->cursor, &ed->buffer, MODE_NORMAL);
    } else if (status == HISTORY_NOTHING_TO_UNDO) {
        editor_set_message(ed, "Already at oldest change");
    } else {
        editor_set_message(ed, "Out of memory");
    }
}

void normal_redo(Editor *ed) {
    HistoryStatus status = history_redo(&ed->history, &ed->buffer, &ed->cursor);

    if (status == HISTORY_OK) {
        cursor_clamp(&ed->cursor, &ed->buffer, MODE_NORMAL);
    } else if (status == HISTORY_NOTHING_TO_REDO) {
        editor_set_message(ed, "Already at newest change");
    } else {
        editor_set_message(ed, "Out of memory");
    }
}

static void yank_line(Editor *ed){
    const char *text;
    text = buffer_line_text(&ed->buffer,ed->cursor.row);
    char *copy = malloc(ed->buffer.lines[ed->cursor.row].length+1);
    if(copy ==NULL){
        editor_set_message(ed, "out of memory");
        return;
    }
    strcpy(copy,text);
    free(ed->yank);
    ed->yank =copy;
}

static void paste_line(Editor *ed){
    if(ed->yank ==NULL){
        return;
    }
    if (!editor_begin_change(ed)) {
        editor_set_message(ed, "out of memory");
        return;
    }
    int row = ed->cursor.row + 1;
    if (!buffer_insert_empty_line(&ed->buffer, row)) {
        editor_set_message(ed, "out of memory");
    }
    else if(!buffer_set_line(&ed->buffer,row,ed->yank,strlen(ed->yank))){
        buffer_delete_line(&ed->buffer,row);
        editor_set_message(ed, "out of memory");
    }
    else {
        cursor_move_to_first_non_blank(&ed->cursor, &ed->buffer,ed->mode, row);
    }
    editor_end_change(ed);
}

void normal_mode_handle_key(Editor *ed, int key) {
    editor_set_message(ed, "");

    if (ed->pending_key == 'd') {
        ed->pending_key = 0;
        if (key == 'd') {
            yank_line(ed);
            normal_delete_line(ed);
        }
        return;
    }
    if (ed->pending_key == 'g')
    {
        ed->pending_key = 0;
        if (key == 'g'){
            cursor_move_to_first_non_blank(&ed->cursor,&ed->buffer,MODE_NORMAL,0);
        }
        return;
    }

    if (ed->pending_key == 'y') {
        ed->pending_key = 0;
        if (key == 'y') yank_line(ed);
        return;
    }
    

    switch (key) {
        case 'h': cursor_move_left(&ed->cursor); break;
        case VIM_KEY_LEFT: cursor_move_left(&ed->cursor); break;
        case 'j': cursor_move_down(&ed->cursor, &ed->buffer, MODE_NORMAL); break;
        case VIM_KEY_DOWN: cursor_move_down(&ed->cursor, &ed->buffer,MODE_NORMAL);break;
        case 'k': cursor_move_up(&ed->cursor, &ed->buffer, MODE_NORMAL); break;
        case VIM_KEY_UP :cursor_move_up(&ed->cursor, &ed->buffer, MODE_NORMAL); break;
        case 'l': cursor_move_right(&ed->cursor, &ed->buffer, MODE_NORMAL); break;
        case VIM_KEY_RIGHT:cursor_move_right(&ed->cursor, &ed->buffer, MODE_NORMAL); break;
        case 'i': insert_mode_enter(ed); break;
        case 'a':
            cursor_move_right(&ed->cursor, &ed->buffer, MODE_INSERT);
            insert_mode_enter(ed);
            break;
        case 'o': normal_open_line(ed, ed->cursor.row + 1); break;
        case 'O': normal_open_line(ed, ed->cursor.row); break;

        case 'x': normal_delete_char(ed); break;
        case 'd': ed->pending_key = 'd'; break;

        case ':': command_mode_enter(ed); break;
        case 'u': normal_undo(ed); break;
        case VIM_KEY_CTRL_R: normal_redo(ed); break;
        case '0':cursor_move_line_start(&ed->cursor);break;
        case '$':cursor_move_line_end(&ed->cursor,&ed->buffer);break;
        case 'w':cursor_move_word_forward(&ed->cursor, &ed->buffer); break;
        case 'b':cursor_move_word_backward(&ed->cursor, &ed->buffer); break;
        case '^':cursor_move_to_first_non_blank(&ed->cursor, &ed->buffer, MODE_NORMAL, ed->cursor.row); break;
        case 'g':ed->pending_key = 'g';break;
        case 'G':cursor_move_to_first_non_blank(&ed->cursor,&ed->buffer, MODE_NORMAL, buffer_line_count(&ed->buffer) - 1);break;
        case 'A':cursor_set_col(&ed->cursor,buffer_line_length(&ed->buffer, ed->cursor.row));insert_mode_enter(ed);break;
        case 'I':cursor_set_col(&ed->cursor, (int)strspn(buffer_line_text(&ed->buffer, ed->cursor.row), " \t"));insert_mode_enter(ed);break;
        case 'y':ed->pending_key = 'y';break;
        case 'p':paste_line(ed);break;
    }
}
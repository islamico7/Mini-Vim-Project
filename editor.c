#include "editor.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "command_mode.h"
#include "file_io.h"
#include "insert_mode.h"
#include "normal_mode.h"

bool editor_init(Editor *ed, const char *filename) {
    memset(ed, 0, sizeof(*ed)); 
    ed->filename = filename;

    if (!buffer_init(&ed->buffer)) {
        fprintf(stderr, "editor_init: failed to allocate buffer\n");
        return false;
    }

    history_init(&ed->history);

    FileStatus status = file_load(filename, &ed->buffer);

    if (status == FILE_NOT_FOUND) {
        editor_set_message(ed, "New file");
    } else if (status != FILE_OK) {
        fprintf(stderr, "%s: %s\n", filename, file_status_message(status));
        editor_free(ed);
        return false;
    }
    return true;
}

void editor_free(Editor *ed) {
    history_free(&ed->history);
    buffer_free(&ed->buffer);
    free(ed->yank);
}

void editor_handle_key(Editor *ed, int key) {
    switch (ed->mode) {
        case MODE_NORMAL:  normal_mode_handle_key(ed, key);  break;
        case MODE_INSERT:  insert_mode_handle_key(ed, key);  break;
        case MODE_COMMAND: command_mode_handle_key(ed, key); break;
    }
}

void editor_set_message(Editor *ed, const char *text) {
    snprintf(ed->message, sizeof(ed->message), "%s", text);
}

bool editor_begin_change(Editor *ed) {
    if (ed->change_open) { // in insert mode
        return true;
    }
    if (!history_begin_change(&ed->history, &ed->buffer, &ed->cursor)) { //take snapshot 
        return false;
    }
    ed->change_open = true;
    return true;
}

void editor_end_change(Editor *ed) {
    ed->change_open = false;
}

bool editor_is_modified(const Editor *ed) {
    return history_is_modified(&ed->history);
}
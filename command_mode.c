#include "command_mode.h"
#include <string.h>
#include "file_io.h"
#include "vim_io.h"

bool command_write_file(Editor *ed) {
    FileStatus status = file_save(ed->filename, &ed->buffer);

    if (status != FILE_OK) {
        editor_set_message(ed, file_status_message(status));
        return false;
    }

    history_mark_saved(&ed->history);
    editor_set_message(ed, "Written");
    return true;
}

void command_mode_enter(Editor *ed) {
    ed->command[0] = '\0';
    ed->command_length = 0;
    ed->mode = MODE_COMMAND;
}

bool command_execute(Editor *ed, const char *command) {
    if (strcmp(command, "w") == 0) {
        command_write_file(ed);
        return true;
    }

    if (strcmp(command, "q") == 0) {
        if (editor_is_modified(ed)) {
            editor_set_message(ed, "No write since last change (add ! to override)");
        } else {
            ed->should_quit = true;
        }
        return true;
    }

    if (strcmp(command, "wq") == 0) {
        if (command_write_file(ed)) {
            ed->should_quit = true;
        }
        return true;
    }

    if (strcmp(command, "q!") == 0) {
        ed->should_quit = true;
        return true;
    }

    editor_set_message(ed, "Unknown command");
    return false;
}

void command_mode_handle_key(Editor *ed, int key) {
    if (key == VIM_KEY_ESC) {
        ed->mode = MODE_NORMAL;
        return;
    }

    if (key == VIM_KEY_ENTER) {
        ed->mode = MODE_NORMAL;
        if (ed->command_length > 0) {
            command_execute(ed, ed->command);
        }
        return;
    }

    if (key == VIM_KEY_BACKSPACE) {
        if (ed->command_length > 0) {
            ed->command_length--;
            ed->command[ed->command_length] = '\0';
        } else {
            ed->mode = MODE_NORMAL;
        }
        return;
    }

    if (key >= 32 && key <= 126 && ed->command_length < EDITOR_COMMAND_SIZE - 1) {
        ed->command[ed->command_length] = (char)key;
        ed->command_length++;
        ed->command[ed->command_length] = '\0';
    }
}
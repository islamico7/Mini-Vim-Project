/* 
 *
 * Commands: :w  :q  :wq  :q!
 * Quitting with unsaved changes is refused exactly as in Vim.
 * An unknown command shows an error message and changes nothing.
 */
#ifndef COMMAND_MODE_H
#define COMMAND_MODE_H

#include <stdbool.h>
#include "editor.h"

void command_mode_enter(Editor *ed);                    /* clears ed->command, mode = MODE_COMMAND */
void command_mode_handle_key(Editor *ed, int key);      /* Enter runs it, Esc cancels, Backspace edits */

/* Runs one command (text WITHOUT the ':'). Returns false if it was unknown. */
bool command_execute(Editor *ed, const char *command);

#endif /* COMMAND_MODE_H */

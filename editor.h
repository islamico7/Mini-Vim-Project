/* editor.h -- the whole state of the editor and the key dispatcher.
 * Owner: Member B.
 *
 * One Editor struct is created in main() and a pointer to it is passed to
 * every function that needs it. There are no global variables.
 */
#ifndef EDITOR_H
#define EDITOR_H

#include <stdbool.h>
#include "buffer.h"
#include "editor_types.h"
#include "history.h"

#define EDITOR_MESSAGE_SIZE 128
#define EDITOR_COMMAND_SIZE 128

typedef struct {
    Buffer buffer;
    History history;
    Cursor cursor;
    Mode mode;
    const char *filename;                 /* not owned: points into argv */
    char message[EDITOR_MESSAGE_SIZE];    /* shown in the status area; "" when none */
    char command[EDITOR_COMMAND_SIZE];    /* text typed after ':' */
    int command_length;
    int pending_key;                      /* 0, or 'd' while waiting for the 2nd key of dd */
    bool change_open;                     /* a history snapshot was already taken for this change */
    int scroll_row;                       /* first buffer row on screen (updated by screen.c) */
    bool should_quit;
} Editor;

/* Loads the file (or starts empty if it does not exist). On a file we must
 * refuse, prints the reason to stderr and returns false. */
bool editor_init(Editor *ed, const char *filename);
void editor_free(Editor *ed);

/* Calls the handler of ed->mode. Unknown keys are ignored. */
void editor_handle_key(Editor *ed, int key);

void editor_set_message(Editor *ed, const char *text);   /* copies, truncating safely */

/* Undo grouping. begin takes ONE snapshot and does nothing if a change is
 * already open (so an Insert session stays a single undo step). Returns
 * false on out-of-memory: then do not modify the buffer. */
bool editor_begin_change(Editor *ed);
void editor_end_change(Editor *ed);

bool editor_is_modified(const Editor *ed);

#endif /* EDITOR_H */

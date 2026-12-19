/* history.h -- undo / redo using full snapshots of the buffer.
 *
 * Idea: before every change, push a copy of the current state on the undo
 * stack. Undo swaps the current state with the top of the undo stack (and
 * pushes the current state on the redo stack). Redo does the opposite.
 * A new change clears the redo stack.
 *
 * "Modified" is NOT stored as a bool. Every text state gets a version number.
 * history_mark_saved() remembers the version that is on disk, and
 *     modified == (current_version != saved_version)
 * This gives Vim's behaviour: undo back to the saved text -> unmodified,
 * and :w then u -> modified (the text now differs from the file).
 */
#ifndef HISTORY_H
#define HISTORY_H

#include <stdbool.h>
#include "buffer.h"
#include "editor_types.h"

#define HISTORY_MAX_STEPS 200   /* we need at least 100; the oldest step is dropped beyond this */

typedef struct {
    Buffer buffer;   /* deep copy of the text */
    Cursor cursor;   /* cursor to restore */
    int version;     /* version number of this text state */
} Snapshot;

typedef struct {
    Snapshot undo[HISTORY_MAX_STEPS];
    int undo_count;
    Snapshot redo[HISTORY_MAX_STEPS];
    int redo_count;
    int current_version;   /* starts at 0 */
    int saved_version;     /* starts at 0: a freshly loaded file is unmodified */
    int next_version;      /* starts at 1; used to number new states */
} History;

typedef enum {
    HISTORY_OK,
    HISTORY_NOTHING_TO_UNDO,
    HISTORY_NOTHING_TO_REDO,
    HISTORY_NO_MEMORY
} HistoryStatus;

void history_init(History *hist);
void history_free(History *hist);   /* frees every snapshot */

/* Call ONCE right BEFORE a change (a whole Insert session = one call, made
 * on its first real change). Returns false if out of memory; in that case
 * the caller must NOT make the change. */
bool history_begin_change(History *hist, const Buffer *buf, const Cursor *cursor);

/* Replace *buf and *cursor with the previous / next state. */
HistoryStatus history_undo(History *hist, Buffer *buf, Cursor *cursor);
HistoryStatus history_redo(History *hist, Buffer *buf, Cursor *cursor);

void history_mark_saved(History *hist);              /* call after a successful :w */
bool history_is_modified(const History *hist);

#endif /* HISTORY_H */

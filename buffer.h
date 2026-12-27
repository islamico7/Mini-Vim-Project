/* buffer.h -- the text of the file: a growable array of growable lines.

 * Conventions for every function below:
 *  - rows and columns are 0-based ints;
 *  - functions that change the buffer return true on success. On failure
 *    (bad row/col or out of memory) they return false and leave the buffer
 *    exactly as it was, so the caller can show a message instead of crashing.
 */
#ifndef BUFFER_H
#define BUFFER_H

#include <stdbool.h>

typedef struct {
    char *text;      /* NUL-terminated */
    int length;      /* number of characters, not counting the NUL */
    int capacity;    /* bytes allocated for text */
} Line;

typedef struct {
    Line *lines;
    int count;       /* always >= 1: an empty file is ONE empty line */
    int capacity;    /* number of Line slots allocated */
    bool empty; 
} Buffer;

/* ---- Lifetime ---- */
bool buffer_init(Buffer *buf);                       /* buffer with one empty line */
void buffer_free(Buffer *buf);
bool buffer_clone(const Buffer *src, Buffer *dst);   /* deep copy into an uninitialised dst (undo) */

/* ---- Reading (safe for any row: an invalid row gives 0 or "") ---- */
int         buffer_line_count(const Buffer *buf);
int         buffer_line_length(const Buffer *buf, int row);
const char *buffer_line_text(const Buffer *buf, int row);

/* ---- Used by file_io while loading ---- */
bool buffer_set_line(Buffer *buf, int row, const char *text, int length);  /* replace a line */
bool buffer_append_line(Buffer *buf, const char *text, int length);        /* add after the last line */

/* ---- Editing ---- */
bool buffer_insert_char(Buffer *buf, int row, int col, char c);  /* 0 <= col <= length */
bool buffer_delete_char(Buffer *buf, int row, int col);          /* 0 <= col <  length (x, Backspace) */
bool buffer_split_line(Buffer *buf, int row, int col);           /* Enter in Insert mode */
bool buffer_join_with_next(Buffer *buf, int row);                /* Backspace at col 0: join row-1 with row */
bool buffer_insert_empty_line(Buffer *buf, int row);             /* the new empty line becomes 'row' (o / O) */
bool buffer_delete_line(Buffer *buf, int row);                   /* dd; if it was the only line, leaves one empty line */

#endif /* BUFFER_H */

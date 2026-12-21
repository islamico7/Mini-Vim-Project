/* file_io.h -- loading and saving the file.
 *
 * If a file contains something we cannot represent (NUL bytes, tabs, UTF-8, ...),
 * file_load must REFUSE with FILE_ERR_UNSUPPORTED instead of truncating.
 */
#ifndef FILE_IO_H
#define FILE_IO_H

#include "buffer.h"

typedef enum {
    FILE_OK,
    FILE_NOT_FOUND,        /* load only: not an error, start with an empty buffer */
    FILE_ERR_OPEN,         /* exists but cannot be opened (permissions, directory, ...) */
    FILE_ERR_READ,
    FILE_ERR_WRITE,
    FILE_ERR_UNSUPPORTED,  /* characters outside printable ASCII: refuse to open */
    FILE_ERR_TOO_LARGE,    /* more lines or longer lines than we can index with int */
    FILE_ERR_NO_MEMORY
} FileStatus;

/* Fills an already-initialised buffer. On any status other than FILE_OK
 * the buffer must be left valid (one empty line). */
FileStatus file_load(const char *path, Buffer *buf);

/* Writes every line followed by '\n'. Idea: write to a temporary file and
 * rename() it over the original, so a failed save never destroys old data. */
FileStatus file_save(const char *path, const Buffer *buf);

/* Human readable text for the status bar, e.g. "cannot write file". */
const char *file_status_message(FileStatus status);

#endif /* FILE_IO_H */

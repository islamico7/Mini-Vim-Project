
#ifndef INSERT_MODE_H
#define INSERT_MODE_H

#include "editor.h"

void insert_mode_enter(Editor *ed);    /* sets the mode; does not move the cursor */
void insert_mode_leave(Editor *ed);    /* Esc: Normal mode, cursor one left, ends the change */
void insert_mode_handle_key(Editor *ed, int key);

#endif /* INSERT_MODE_H */

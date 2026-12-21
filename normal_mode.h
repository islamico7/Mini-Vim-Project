/* normal_mode.h -- keys in Normal mode. Owner: Member B.
 *
 * h j k l   move            x      delete char under cursor
 * dd        delete line     i a    enter Insert mode before / after cursor
 * o O       open line below / above, then enter Insert mode
 * u         undo            Ctrl-R redo        :  open the command prompt
 */
#ifndef NORMAL_MODE_H
#define NORMAL_MODE_H

#include "editor.h"

void normal_mode_handle_key(Editor *ed, int key);

#endif /* NORMAL_MODE_H */

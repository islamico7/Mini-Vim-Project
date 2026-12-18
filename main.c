/* main.c -- entry point of Mini-Vim */
#include <stdio.h>
#include "vim_io.h"
#include "editor.h"
#include "screen.h"

int main(int argc, char **argv)
{
    Editor ed;
    int key;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    if (!editor_init(&ed, argv[1]))
        return 1;                  

    while (!ed.should_quit) {
        screen_render(&ed);          /* 1. text + status bar + cursor */
        key = read_key();            /* 2. one keystroke (int, not char!) */
        if (key == VIM_KEY_EOF)      /*    input ended -> must stop */
            break;
        editor_handle_key(&ed, key); /* 3-5. dispatch by mode and apply */
    }

    editor_free(&ed);
    clear_screen();
    return 0;
}
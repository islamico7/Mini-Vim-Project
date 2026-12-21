#include "screen.h"
#include "vim_io.h"
#include <stdio.h>

static void draw_text_rows(const Editor *ed)
{
    for(int i=0;i<SCREEN_TEXT_ROWS;i++)
    {
        int row =ed->scroll_row+i;
        if(row < buffer_line_count(&ed->buffer))
        {
            printf("%.*s\n",SCREEN_COLS,buffer_line_text(&ed->buffer,row));
        }
        else
        {
            printf("~\n");
        }
    }
} 


static void draw_status_bar(const Editor *ed)
{
    const char *mode_name,*file_name;

    if(ed->mode == MODE_NORMAL)
    {
         mode_name = "NORMAL";
    }
    else if (ed->mode == MODE_INSERT)
    {
         mode_name = "INSERT";
    }
    else    
    {
        mode_name = "COMMAND";
    }
    if (ed->filename != NULL)
    {
        file_name = ed->filename;       
    }
    else
    {
        file_name = "[NO NAME]";
    }
    
    printf("%s File name:%s row:%d col:%d\n",mode_name,file_name,ed->cursor.row+1,ed->cursor.col+1);    
     
}


static void draw_message_line(const Editor *ed)
{
    if(ed->mode == MODE_COMMAND)
    {
        printf(":%.*s",SCREEN_COLS-1,ed->command);
    }
    else 
    {
        printf("%.*s",SCREEN_COLS,ed->message);
    }
}

void screen_render(Editor *ed)
{
    if(ed->cursor.row < ed->scroll_row)
    {
        ed->scroll_row=ed->cursor.row;
    }
    else if(ed->cursor.row >= ed->scroll_row + SCREEN_TEXT_ROWS)
    {
        ed->scroll_row = ed->cursor.row - SCREEN_TEXT_ROWS+1;
    }
    
    clear_screen();

    draw_text_rows(ed);

    draw_status_bar(ed);

    draw_message_line(ed);

    if(ed->mode != MODE_COMMAND)
    {
        move_cursor(ed->cursor.row - ed->scroll_row + 1, ed->cursor.col + 1);
    }
    else
    {
        move_cursor(SCREEN_ROWS, ed->command_length + 2);
    }    

    fflush(stdout);
}
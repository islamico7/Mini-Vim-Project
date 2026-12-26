#include "screen.h"
#include "vim_io.h"
#include <stdio.h>

static int line_rows(const Buffer *buf, int row)
{
    int len=buffer_line_length(buf,row);
    if(len == 0)
    {
        return 1;
    }
    else
    {
        return (len-1)/SCREEN_COLS + 1;
    }
}

static int cursor_screen_row(const Editor *ed)
{
    int rows=0;
    for(int i=ed->scroll_row;i<ed->cursor.row;i++)
    {
        rows += line_rows(&ed->buffer,i);
    }
    rows += ed->cursor.col / SCREEN_COLS;
    return rows;
}
static void draw_text_rows(const Editor *ed)
{
    int screen_row=0;
    int row = ed->scroll_row;
    int count = buffer_line_count(&ed->buffer);
    while(screen_row < SCREEN_TEXT_ROWS && row < count)
    {
        int len = buffer_line_length(&ed->buffer,row);
        const char *text = buffer_line_text(&ed->buffer,row);
        int offset = 0;
        
        do
        {
            printf("%.*s\n",SCREEN_COLS,text+offset);
            offset += SCREEN_COLS;
            screen_row++;
        }while(offset < len && screen_row < SCREEN_TEXT_ROWS);
        row++;
    }
    while (screen_row < SCREEN_TEXT_ROWS)
    {
    printf("~\n");
    screen_row++;
    }
}
/*static void draw_text_rows(const Editor *ed)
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
*/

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
   while(ed->scroll_row < ed->cursor.row && cursor_screen_row(ed) >= SCREEN_TEXT_ROWS)
   {
    ed->scroll_row++;
   }
    
    clear_screen();

    draw_text_rows(ed);

    draw_status_bar(ed);

    draw_message_line(ed);

    if(ed->mode != MODE_COMMAND)
    {
        int srow = cursor_screen_row(ed);
        if(srow > SCREEN_TEXT_ROWS-1)
        {
            srow=SCREEN_TEXT_ROWS-1;
        }
        move_cursor(srow+1, ed->cursor.col % SCREEN_COLS + 1);
    }
    else
    {
        move_cursor(SCREEN_ROWS, ed->command_length + 2);
    }    

    fflush(stdout);
}
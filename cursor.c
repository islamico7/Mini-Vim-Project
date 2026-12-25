#include "cursor.h"

// cursor max col is the maximum column index at any row
int cursor_max_col(const Buffer *buf, int row, Mode mode)
{
    int len = buffer_line_length(buf, row);
    if (mode == MODE_NORMAL || mode == MODE_COMMAND)
    {
        if (len == 0)
        {
            return 0;
        }
        else
        {
            return len - 1;
        }
    }
    else if (mode == MODE_INSERT)
    {
        return len;
    }
    else
        return 0;
}

// cursor desired col is the column index that the cursor wants to be at when moving up or down
void cursor_set_col(Cursor *cur, int col)
{
    cur->col = col;
    cur->desired_col = col;
}

// clamp the cursor position to be within the bounds of the buffer
void cursor_clamp(Cursor *cur, const Buffer *buf, Mode mode)
{

    if (cur->row < 0)
    {
        cur->row = 0;
    }
    else if (cur->row > buffer_line_count(buf) - 1)
    {
        cur->row = buffer_line_count(buf) - 1;
    }
    if (cur->col < 0)
    {
        cur->col = 0;
    }
    else if (cur->col > cursor_max_col(buf, cur->row, mode))
    {
        cur->col = cursor_max_col(buf, cur->row, mode);
    }
}

void cursor_move_right(Cursor *cur, const Buffer *buf, Mode mode)
{
    if (cur->col < cursor_max_col(buf, cur->row, mode))
    {
        cur->col++;
        cur->desired_col = cur->col;
    }
}

void cursor_move_left(Cursor *cur)
{
    if (cur->col > 0)
    {
        cur->col--;
        cur->desired_col = cur->col;
    }
}

void cursor_move_up(Cursor *cur, const Buffer *buf, Mode mode)
{
    if (cur->row > 0)
    {
        cur->row--;
        int max_col = cursor_max_col(buf, cur->row, mode);
        if(cur->desired_col<max_col){
            cur->col=cur->desired_col;
        }
        else{
            cur->col=max_col;
        }
    }
}
void cursor_move_down(Cursor *cur, const Buffer *buf, Mode mode)
{
    if (cur->row < buffer_line_count(buf) - 1)
    {
        cur->row++;
        int max_col = cursor_max_col(buf, cur->row, mode);
        if(cur->desired_col<max_col){
            cur->col=cur->desired_col;
        }
        else{
            cur->col=max_col;
        }
    }
}

//bonus functions 0 case: move cursor to the start of the line
void cursor_move_line_start(Cursor *cur)
{
    cur->col = 0;
    cur->desired_col = 0;
}

//bonus functions $ case: move cursor to the end of the line
void cursor_move_line_end(Cursor *cur, const Buffer *buf)
{
    cur->col = cursor_max_col(buf, cur->row, MODE_NORMAL);
    cur->desired_col = CURSOR_END_OF_LINE;
}

//bonus functions find the first non-blank column in a line
int cursor_first_non_blank_col(const Buffer *buf, int row)
{
    int len = buffer_line_length(buf,row);
    const char *text = buffer_line_text(buf,row);
    if (len == 0)
    {
        return 0;
    }
    for (int i = 0; i < len; i++)
    {
        if (text[i] != ' ' && text[i] != '\t')
        {
            return i;
        }
    }
    return len-1; 
}

void cursor_move_to_first_non_blank(Cursor *cur, const Buffer *buf, Mode mode, int row)
{
    cur->row = row;
    cursor_clamp(cur,buf,mode);
    cur->col = cursor_first_non_blank_col(buf,cur->row);
    cur->desired_col=cur->col;
}

static int char_class(char c)
{
    if(c==' ')
    {
        return 0;
    }
    else if(c>='a' && c<='z')
    {
        return 1;
    }
    else if(c>='A' && c<='Z')
    {
        return 1;
    }
    else if(c>='0' && c<='9')
    {
        return 1;
    }
    else if(c=='_')
    {
        return 1;
    }
    else return 2;

}

void cursor_move_word_forward(Cursor *cur, const Buffer *buf)
{
    int col = cur->col;
    int row=cur->row;
    int len = buffer_line_length(buf,row);
    const char *text=buffer_line_text(buf,row);
   
    if(len>0&&char_class(text[col])!=0)
    {
         int cls=char_class(text[col]);
        while (col<len && char_class(text[col])==cls)
        {
            col++;  
        }
    }
    while(1)
    {
        if(col<len)
        {
            if(char_class(text[col])!=0)
            {
                break;
            }
            col++;
        }
        else 
        {
            if(row==buffer_line_count(buf)-1)
            {
                if(len==0)
                {
                    col=0;
                    break;
                }
                col=len-1;
                break;
            }
            row++;
            col=0;
            text=buffer_line_text(buf,row);
            len=buffer_line_length(buf,row);
            if(len==0)
            {
                break;
            }
        }
    }
    cur->row = row;
    cur->col = col;
    cur->desired_col = col;
}

void cursor_move_word_backward(Cursor *cur,const Buffer *buf)
{
    int col = cur->col;
    int row=cur->row;
    int len = buffer_line_length(buf,row);
    const char *text=buffer_line_text(buf,row);
    while (1)
    {
        if(col>0)
        {
            col--;
            if(text[col]!=' ')
            {
                break;
            }
        }
        else
        {
            if(row==0)
            {
                break;
            }
            row--;
            len = buffer_line_length(buf,row);
            text=buffer_line_text(buf,row);
            if(len==0)
            {
                col=0;
                break;
            }
            col=len;
        }
    }
    if(len>0&&char_class(text[col])!=0)
    {
        int cls=char_class(text[col]);
        while(col>0&&(char_class(text[col-1])==cls))
        {
            col--;
        }
    }
    cur->row = row;
    cur->col = col;
    cur->desired_col = col;
}
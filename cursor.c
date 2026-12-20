#include "cursor.h"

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

void cursor_set_col(Cursor *cur, int col)
{
    cur->col = col;
    cur->desired_col = col;
}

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
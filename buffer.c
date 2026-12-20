#include "buffer.h"
#include <stdbool.h>
#include<stdlib.h>
#include<string.h>

bool buffer_init(Buffer *buf){
    if(buf==NULL){
        return false;
    }
    buf->capacity=4;
    buf->count=1;
    
    //first row allocation
    buf->lines=malloc(buf->capacity*sizeof(Line));
    if (buf->lines == NULL) {
        buf->capacity = 0;
        buf->count = 0;
        return false;
    }
    
    int first_cap = 16;
    buf->lines[0].capacity = first_cap;
    buf->lines[0].text=malloc(first_cap);
    if(buf->lines[0].text==NULL){
        free(buf->lines);
        buf->lines = NULL;
        buf->capacity = 0;
        buf->count = 0;
        return false;
    }
    buf->lines[0].text[0] = '\0';
    buf->lines[0].length = 0;

    return true;
}

void buffer_free(Buffer *buf){
    if(buf==NULL||buf-> lines ==NULL){
         return;
    }
    for(int i=0;i<buf->count;i++){
        free(buf->lines[i].text);
    }
    free(buf->lines);
    buf-> lines =NULL;
    buf->count=0;
    buf->capacity=0;
    
}

int buffer_line_count(const Buffer *buf){
    if(buf==NULL){
        return 0;
    }
    return buf->count;
}

int buffer_line_length(const Buffer *buf, int row){
    if(buf==NULL || buf->lines == NULL ||row < 0 || row >= buf->count){
        return 0;
    }
    return buf->lines[row].length;
}

const char *buffer_line_text(const Buffer *buf, int row){
    if(buf==NULL || buf->lines == NULL ||row < 0 || row >= buf->count){
        return "";
    }
    return buf->lines[row].text;
}

bool buffer_insert_char(Buffer *buf, int row, int col, char c){
    
    if(buf==NULL || buf->lines==NULL || row < 0 || row >= buf->count || col<0 || col>(buf->lines[row].length)){
        return false;
    }
    Line *line = &buf->lines[row];
    int needed = line->length+2;
    if(needed > line->capacity){
        int new_capacity= (line->capacity)? line->capacity*2 : 16;
        while(needed>new_capacity){
            new_capacity *= 2;
        }
        char *tmp=realloc(line->text,(size_t)new_capacity);
        if(tmp !=NULL){
            line->text=tmp;
            line->capacity=new_capacity;
        }
        else{
            return false;
        }
    }
    memmove(line->text+col+1 , line->text+col , (size_t)(line->length-col+1));
    line->text[col]=c;
    line->length++;
    return true;
}

bool buffer_delete_char(Buffer *buf, int row, int col){
    if(buf == NULL|| buf->lines == NULL || row<0 || row>=buf->count || col<0 || col>=buf->lines[row].length){
        return false;
    }
    Line *line = &buf->lines[row];
    memmove(line->text+col,line->text+col+1,(size_t)(line->length-col));
    line->length--;
    return true;

}


bool buffer_split_line(Buffer *buf, int row, int col){
    if(buf == NULL|| buf->lines == NULL || row<0 || row>=buf->count || col<0 || col>buf->lines[row].length){
        return false;
    }

    int new_cap =(buf->capacity)? buf->capacity*2 : 4;
    if(buf->count==buf->capacity){
        Line *tmp=realloc(buf->lines,(size_t)(new_cap)*sizeof(Line));
        if(tmp ==NULL){
            return false;
        }
        buf->capacity=new_cap;
        buf->lines=tmp;
    }
    int tail_len = buf->lines[row].length - col;
    int new_text_cap = (tail_len + 1 < 16) ? 16 : tail_len + 1;

    char *new_text=malloc((size_t)new_text_cap);
    if(new_text ==NULL){
        return false;
    }
    
    //move the next rows one step down
    memmove(&buf->lines[row+2],&buf->lines[row+1],(size_t)((buf->count-row-1)*sizeof(Line)));


    Line *cur  = &buf->lines[row];
    Line *next = &buf->lines[row + 1];
    memmove(new_text,cur->text+col,(size_t)tail_len);
    new_text[tail_len] = '\0';
    
    next->text = new_text;
    next->length = tail_len;
    next->capacity = new_text_cap;
    
    cur->text[col] = '\0';
    cur->length = col;

    buf->count++;
    return true;
}


bool buffer_join_with_next(Buffer *buf, int row){
    if(buf == NULL|| buf->lines == NULL || row<0 || row+1 >=buf->count){
        return false;
    }
    Line *line = &buf->lines[row];
    int needed=buf->lines[row+1].length + line->length +1;
    int new_capacity;
    if(line->capacity < needed){
        new_capacity=(line->capacity)? line->capacity*2:16;
        while( new_capacity< needed){
            new_capacity*=2;
        }
        char *tmp =realloc(line->text,(size_t)(new_capacity));
        if(tmp ==NULL){
            return false;
        }
        line->text= tmp;
        line->capacity=new_capacity;
        
    }
    memmove(line->text + line->length , buf->lines[row+1].text , (size_t)(buf->lines[row+1].length)+1);
    free(buf->lines[row+1].text);
    memmove(&buf->lines[row+1],&buf->lines[row+2],(size_t)((buf->count - (row+2) )*sizeof(Line)));
    line->length = needed-1;
    buf->count --;
    return true;
}    

bool buffer_insert_empty_line(Buffer *buf, int row){
    if(buf == NULL|| buf->lines == NULL || row<0 || row > buf->count){
        return false;
    }
    int needed = buf->count+1;
    int new_capacity;
    if(buf->capacity < needed){
        new_capacity=(buf->capacity)? buf->capacity*2:16;
        while( new_capacity< needed){
            new_capacity*=2;
        }
        Line *tmp;
        tmp = realloc(buf->lines,(size_t)(new_capacity*sizeof(Line)));
        if(tmp == NULL){
            return false;
        }
        buf->lines=tmp;
        buf->capacity =new_capacity;
    }
    
    char *text_tmp = malloc(16);
    if(text_tmp == NULL){
        return false;    
    } 
    
    memmove(&buf->lines[row+1],&buf->lines[row],(size_t)((buf->count-row)*sizeof(Line)));
    buf->lines[row].text = text_tmp;
    buf->lines[row].text[0]='\0';
    buf->lines[row].length=0;
    buf->lines[row].capacity=16;
    buf->count++;
    return true;
}

bool buffer_delete_line(Buffer *buf, int row){
    if(buf == NULL|| buf->lines == NULL || row<0 || row >=buf->count){
        return false;
    }
    if(buf->count == 1){
        buf->lines[0].text[0] = '\0';
        buf->lines[0].length = 0;
        return true;
    }
    free(buf->lines[row].text);
    memmove(&buf->lines[row],&buf->lines[row+1],(size_t)((buf->count - row - 1)*sizeof(Line)));
    buf->count--;
    return true;

}

bool buffer_set_line(Buffer *buf, int row, const char *text, int length);
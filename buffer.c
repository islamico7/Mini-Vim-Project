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
    if(buf==NULL || row < 0 || row >= buf->count){
        return -1;
    }
    return buf->lines[row].length;
}

const char *buffer_line_text(const Buffer *buf, int row){
    if(buf==NULL || row < 0 || row >= buf->count){
        return NULL;
    }
    return buf->lines[row].text;
}
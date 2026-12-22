#include "file_io.h"
#include <stdlib.h>
#include <stdio.h>
#include <errno.h>
#include<stdbool.h>


const char *file_status_message(FileStatus status){
    switch (status)
    {
    case FILE_OK : return "Ok";
    case FILE_NOT_FOUND : return "new file" ;
    case FILE_ERR_OPEN : return "cannot open file" ;
    case FILE_ERR_READ : return "cannot read file" ; 
    case FILE_ERR_WRITE: return "cannot write file" ; 
    case FILE_ERR_UNSUPPORTED: return "unsupported characters in file" ;
    case FILE_ERR_TOO_LARGE: return "file is too large" ; 
    case FILE_ERR_NO_MEMORY:return "out of memory" ;
    default:
        return "unknown error";
    }
}

FileStatus file_load(const char *path, Buffer *buf){
    if(path == NULL || buf== NULL){
        return FILE_ERR_OPEN;
    }
    FILE *f=fopen(path, "rb");
    if (f == NULL) {
        if(errno==ENOENT){  //ENOENT means No such File or Directory
            return FILE_NOT_FOUND;
        }
        else{
            return FILE_ERR_OPEN;
        }
    }
    Buffer tmp;
    if(!buffer_init(&tmp)){
        fclose(f);
        return FILE_ERR_NO_MEMORY;
    }
    int c;
    while((c = fgetc(f)) != EOF ){
        if((c<32 || c>126) && c!='\n'){
            fclose(f);
            buffer_free(&tmp);
            return FILE_ERR_UNSUPPORTED;
        }
    }
    // ferror(f) returns 0 when the file is ok
    if(ferror(f)!=0){
        fclose(f);
        buffer_free(&tmp);
        return FILE_ERR_READ;
    }

    rewind(f); //return to the start
    char *line_buf = malloc(16);
    if(line_buf ==NULL){
        fclose(f);
        buffer_free(&tmp);
        return FILE_ERR_NO_MEMORY;
    }
    int len = 0; 
    int cap = 16;
    int row =0 ;
    while((c = fgetc(f)) != EOF ){
        if (c == '\n'){
            if(row !=0){
                if (!buffer_append_line(&tmp, line_buf, len)){
                    free(line_buf);
                    fclose(f);
                    buffer_free(&tmp);
                    return FILE_ERR_NO_MEMORY;
                }
                len =0;
                row++;
            }
            else{
                if (!buffer_set_line(&tmp, 0, line_buf, len)) {
                    free(line_buf);
                    fclose(f);
                    buffer_free(&tmp);
                    return FILE_ERR_NO_MEMORY;
                }
                len =0;
                row++;
            }
        }
        else{
            if(len >= cap){
                cap *=2;
                char* tmp_text = realloc(line_buf,(size_t)cap);
                if(tmp_text == NULL){
                    free(line_buf);
                    fclose(f);
                    buffer_free(&tmp);
                    return FILE_ERR_NO_MEMORY;
                }
                line_buf = tmp_text;
            }
            line_buf[len] =(char)c;
            len ++;
        }
    }  
    if (len > 0) {
        bool ok;
        if (row == 0) ok = buffer_set_line(&tmp, 0, line_buf, len);
        else          ok = buffer_append_line(&tmp, line_buf, len);
        if (!ok) {
            free(line_buf);
            fclose(f);
            buffer_free(&tmp);
            return FILE_ERR_NO_MEMORY;
        }
    }     
    buffer_free(buf); // to free the old bufer which contains 1 line      
    *buf =tmp;
    free(line_buf);
    fclose(f);
    return FILE_OK;
}


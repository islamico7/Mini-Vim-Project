#include "file_io.h"
#include <stdlib.h>
#include <stdio.h>
#include <errno.h>
#include<stdbool.h>
#include <limits.h>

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
                if (cap > INT_MAX / 2) {
                free(line_buf);
                fclose(f);
                buffer_free(&tmp);
                return FILE_ERR_TOO_LARGE;
            }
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

FileStatus file_save(const char *path, const Buffer *buf){
    if(path ==NULL || buf == NULL){
        return FILE_ERR_WRITE;
    }
    char tmp_path[512];
    int n =snprintf(tmp_path, sizeof tmp_path, "%s.tmp", path); //snprintf return negative when it fails
    if( n<0 || (size_t)n>=sizeof(tmp_path)){
        return FILE_ERR_WRITE;
    }
    
    FILE *old = fopen(path, "rb");    
    if (old != NULL) {                 
        fclose(old);
        old = fopen(path, "r+b");       //check if the file is read only
        if (old == NULL) {
            return FILE_ERR_WRITE;      
        }
        fclose(old);
    }

    FILE *exists = fopen(tmp_path, "rb");
    if (exists != NULL) {
        fclose(exists);
        return FILE_ERR_WRITE;
    }

    FILE *f = fopen(tmp_path, "wb");  
    if (f == NULL) {
        return FILE_ERR_WRITE;          
    }
    int count = buffer_line_count(buf);
    if (count == 1 && buffer_line_length(buf, 0) == 0){
        count = 0;
    }
    for(int i=0 ; i< count ; i++){
        if(fputs(buffer_line_text(buf, i), f)==EOF){
            fclose(f);
            remove(tmp_path);
            return FILE_ERR_WRITE;
        }
        if(fputc('\n', f)==EOF){
            fclose(f);
            remove(tmp_path);
            return FILE_ERR_WRITE;
        }
        
    }
    if (fclose(f) != 0) {
        remove(tmp_path);
        return FILE_ERR_WRITE;
    }
    
    // rename returns 0 when it succeeds
    if (rename(tmp_path, path) != 0) { 
        char bak_path[512];
        snprintf(bak_path, sizeof bak_path, "%s.bak", path);
        
        FILE *bak = fopen(bak_path, "rb");
        if (bak != NULL) {
            fclose(bak);
            remove(tmp_path);
            return FILE_ERR_WRITE;
        }

        if (rename(path, bak_path) != 0) {
            remove(tmp_path);
            return FILE_ERR_WRITE;
        }
        if (rename(tmp_path, path) != 0) {   
            rename(bak_path, path);          
            remove(tmp_path);
            return FILE_ERR_WRITE;
        }
        remove(bak_path);
    }

    return FILE_OK;
}

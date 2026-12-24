#include "history.h"
#include<stdlib.h>
#include<stdbool.h>
#include<string.h>

void history_init(History *hist){
    if(hist==NULL){
        return;
    }
    hist->current_version=0;
    hist->saved_version=0;
    hist->redo_count=0;
    hist->undo_count=0;
    hist->next_version=1;
}

void history_free(History *hist){
    if(hist==NULL){
        return;
    }
    for(int i=0;i<hist->undo_count;i++){
        buffer_free(&hist->undo[i].buffer);
    }
    for(int i=0;i<hist->redo_count;i++){
        buffer_free(&hist->redo[i].buffer);
    }
    hist->undo_count =0;
    hist->redo_count=0;

}

void history_mark_saved(History *hist){
    if(hist==NULL){
        return;
    }
    hist->saved_version = hist->current_version;
}


bool history_is_modified(const History *hist){
    if(hist==NULL){
        return false;
    }
    if(hist->saved_version != hist->current_version){
        return true;
    }
    return false;
}

bool history_begin_change(History *hist, const Buffer *buf, const Cursor *cursor){
    if(hist==NULL || buf == NULL || cursor ==NULL ){
        return false;
    }
    Snapshot Snap;
    if(!buffer_clone(buf,&Snap.buffer)){
        return false;
    }
    if(hist->undo_count>=HISTORY_MAX_STEPS){
        buffer_free(&hist->undo[0].buffer);
        memmove(&hist->undo[0],&hist->undo[1],(size_t)((hist->undo_count-1)*sizeof(Snapshot)));
        hist->undo_count --;
    }
    Snap.cursor=*cursor;
    Snap.version=hist->current_version;
    hist->undo[hist->undo_count]=Snap;
    hist->undo_count++;
    for(int i=0;i<hist->redo_count;i++){
        buffer_free(&hist->redo[i].buffer);
    }
    hist->redo_count=0;
    hist->current_version = hist->next_version;
    hist->next_version++;
    return true;
}

HistoryStatus history_redo(History *hist, Buffer *buf, Cursor *cursor){
    if(hist==NULL || buf == NULL || cursor ==NULL || hist->redo_count ==0){
        return HISTORY_NOTHING_TO_REDO;
    }
    Snapshot snap , current;
    snap = hist->redo[hist->redo_count - 1];
    current.buffer = *buf;
    current.cursor = *cursor;
    current.version = hist->current_version;
    *buf = snap.buffer;
    *cursor = snap.cursor;
    hist->current_version = snap.version;
    hist->undo[hist->undo_count]=current;
    hist->undo_count++;
    hist->redo_count--;
    return HISTORY_OK;
}

HistoryStatus history_undo(History *hist, Buffer *buf, Cursor *cursor)
{
    if(hist==NULL || buf==NULL || cursor == NULL||hist->undo_count==0)
    {
        return HISTORY_NOTHING_TO_UNDO;
    }
    Snapshot snap,current;

    snap = hist->undo[hist->undo_count-1];
    current.buffer =*buf;
    current.cursor=*cursor;
    current.version=hist->current_version;
    *buf=snap.buffer;
    *cursor=snap.cursor;
    hist->current_version = snap.version;
    hist->redo[hist->redo_count]=current;
    hist->redo_count++;
    hist->undo_count--;
    return HISTORY_OK;



}

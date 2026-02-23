#ifndef _CHVEC_H_
#define _CHVEC_H_


#include"base_declare.h"



typedef struct {
    char* pc;
    size_t current_size;
    size_t max_size;
} Chvec;

//size为不包括\0的大小
Chvec* Chvec_create(size_t size) {
    if(size == 0) {
        puts("Chvec can't init with size 0");
        exit(-1);
    }
    Chvec* cv = (Chvec*)malloc(sizeof(Chvec)*1);
    cv->current_size = 0;
    cv->max_size = size;
    cv->pc = (char*)malloc(sizeof(char)*size);
    return cv;
}

//size为不包括\0的大小
Chvec* Chvec_init_with_pc(char* pc,size_t size) {
    size_t size_i = 16;
    while(size_i < size) {
        size_i = size_i << 1;
    }
    Chvec* cv = Chvec_create(size_i);
    memcpy(cv->pc,pc,size*sizeof(char));
    cv->current_size = size;
    cv->max_size = size_i;
    return cv;
}

static void Chvec_scale_out(Chvec* cv) {
    
    char* bpc = (char*)malloc(sizeof(char)*(cv->max_size<<1));
    memcpy(bpc,cv->pc,cv->max_size*sizeof(char));
    cv->max_size = cv->max_size<<1;
    free(cv->pc);
    cv->pc = bpc;
    
}



void Chvec_push_ch(Chvec* cv,const char c) {
    if(cv->current_size+1 == cv->max_size) {
        Chvec_scale_out(cv);
    }
    cv->pc[cv->current_size] = c;
    cv->current_size++;
}


void clear_Chvec(Chvec* cv) {
    cv->current_size = 0;
} 

void Chvec_push_0(Chvec* cv) {
    if(cv->current_size == cv->max_size) {
        Chvec_scale_out(cv);
    }
    cv->pc[cv->current_size] = '\0';
}


char* Chvec2pc(Chvec* cv) {
    Chvec_push_0(cv);
    return cv->pc;
}

//size为不包括\0的数量大小
void Chvec_fresh_with_pc(Chvec* cv,char* pc,size_t size) {
    size_t size_i = cv->max_size;
    while(size_i < size) {
        size_i = size_i << 1;
    }
    if(size_i!=cv->max_size) {
        cv->pc = (char*)malloc(sizeof(char)*(size_i));
    }
    memcpy(cv->pc,pc,size*sizeof(char));
    cv->current_size = size;
}

char* Chvec_link2pc(Chvec* cv1,Chvec* cv2) {
    size_t total_size = cv1->current_size+cv2->current_size;
    char* b = (char*)malloc(sizeof(char)*(total_size+1));
    memcpy(b,cv1->pc,cv1->current_size*sizeof(char));
    memcpy(b+cv1->current_size,cv2->pc,cv2->current_size*sizeof(char));
    b[total_size] = '\0';
    return b;
}





#endif
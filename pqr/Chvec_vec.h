#ifndef _CHVEC_VEC_H_
#define _CHVEC_VEC_H_


#include"Chvec.h"


typedef struct {
    Chvec* cv;
    size_t current_size;
    size_t max_size;
} Chvec_vec;



Chvec_vec* Chvec_vec_create() {
    Chvec_vec* chvv = (Chvec_vec*)malloc(sizeof(Chvec_vec)*1);
    chvv->current_size = 0;
    chvv->max_size = 1024;
    chvv->cv = (Chvec*)malloc(sizeof(Chvec)*1024);
    return chvv;
}


static void Chvec_vec_scale_out(Chvec_vec* chvv) {
    Chvec* buf_cv;
    buf_cv = (Chvec*)malloc(sizeof(Chvec)*((chvv->max_size)<<2));
    memcpy(buf_cv,chvv->cv,(chvv->max_size)*sizeof(Chvec));
    free(chvv->cv);
    chvv->cv = buf_cv;
    chvv->max_size = (chvv->max_size)<<2;
}

//浅拷贝
void Chvec_vec_push(Chvec_vec* chvv,const Chvec* cv) {
    if(chvv->current_size == chvv->max_size) {
        Chvec_vec_scale_out(chvv);
    }
    chvv->cv[chvv->current_size].pc = cv->pc;
    chvv->cv[chvv->current_size].max_size = cv->max_size;
    chvv->cv[chvv->current_size].current_size = cv->current_size;
    chvv->current_size++;
}



#endif
#ifndef _PC_VEC_H_
#define _PC_VEC_H_

#include"base_declare.h"


typedef struct {
    char** ptr;
    size_t current_size;
    size_t max_size;
} Pc_vec;


Pc_vec* Pc_vec_create() {
    Pc_vec* pcv = (Pc_vec*)malloc(sizeof(Pc_vec)*1);
    pcv->current_size = 0;
    pcv->max_size = 1024;
    pcv->ptr = (char**)malloc(sizeof(char*)*1024);
    return pcv;
}


static void Pc_vec_scale_out(Pc_vec* pcv) {
    char** ppc;
    ppc = (char**)malloc(sizeof(char*)*((pcv->max_size)<<2));
    memcpy(ppc,pcv->ptr,(pcv->max_size)*sizeof(char*));
    free(pcv->ptr);
    pcv->ptr = ppc;
    pcv->max_size = (pcv->max_size)<<2;
}


void Pc_vec_push(Pc_vec* pcv,char* pc) {
    if(pcv->current_size == pcv->max_size) {
        Pc_vec_scale_out(pcv);
    }
    pcv->ptr[pcv->current_size] = pc;
    pcv->current_size++;
}





#endif
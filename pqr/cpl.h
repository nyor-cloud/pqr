#ifndef _CPL_H_
#define _CPL_H_


#include"base_declare.h"
#include"token.h"
#include"Chvec_vec.h"



typedef struct {
    Token* t;//buffer
    Chvec* cv;//buffer
}Buffer;

Buffer* Buffer_init() {
    Buffer* bf = (Buffer*)malloc(sizeof(Buffer)*1);
    bf->t = (Token*)malloc(sizeof(Token)*1);
    bf->cv = Chvec_create(128);
    return bf;
}


typedef struct {
    const char* file_name;
    size_t line_index;
} Finfo;


typedef enum {
    CPL_FILE_TYPE_PQR,
} cplfile_ty;


typedef struct {
    cplfile_ty en;
    Finfo finfo;//直接改为file_name即可，同时lexer中储存line_index数据
    FILE* f;
    Token_vec* tv;

} Cplfile;

typedef struct {
    Cplfile* ptr;
    size_t current_size;
    size_t max_size;
} Cplfile_vec;

Cplfile_vec* Cplfile_vec_create() {
    Cplfile_vec* cv = (Cplfile_vec*)malloc(sizeof(Cplfile_vec)*1);
    cv->current_size = 0;
    cv->max_size = 4;
    cv->ptr = (Cplfile*)malloc(sizeof(Cplfile)*4);
}

static void Cplfile_vec_scale_out(Cplfile_vec* cv) {
    Cplfile* bcfp = (Cplfile*)malloc(sizeof(Cplfile)*(cv->max_size<<1));
    memcpy(bcfp,cv->ptr,cv->max_size*sizeof(Cplfile));
    free(cv->ptr);
    cv->ptr = bcfp;
    cv->max_size = cv->max_size<<1;
}

void Cplfile_vec_push(Cplfile_vec* cv,Cplfile* c) {
    if(cv->current_size == cv->max_size) {
        Cplfile_vec_scale_out(cv);
    }
    cv->ptr[cv->current_size] = *c;
    cv->current_size++;
}


#endif
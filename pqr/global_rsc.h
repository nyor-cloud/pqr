#ifndef _GLOBAL_RSC_C_
#define _GLOBAL_RSC_C_

#include"Chvec_vec.h"
#include"pc_vec.h"


typedef struct {
    FILE** ptr;
    size_t current_size;
    size_t max_size;
} File_vec;

typedef struct {
    Buffer* bf;
    Chvec_vec* chvv;
    Cplfile_vec* cplfv;
    File_vec* fv;
    Pc_vec* pcv;
    int short_word_counter;
    int buf;
}Global_rsc;

//!!!如何处理
Global_rsc* gr;

File_vec* File_vec_create() {
    File_vec* fv = (File_vec*)malloc(sizeof(File_vec*)*1);
    fv->ptr = (FILE**)malloc(sizeof(FILE*)*32);
    fv->current_size = 0;
    fv->max_size = 32;
    return fv;
}

static void File_vec_scale_out(File_vec* fv) {
    FILE** buf = (FILE**)malloc(sizeof(FILE*)*(fv->max_size<<1));
    memcpy(buf,fv->ptr,fv->max_size*sizeof(FILE*));
    free(fv->ptr);
    fv->ptr = buf;
    fv->max_size = fv->max_size<<1;
}
void File_vec_push(File_vec* fv,FILE* f) {
    if(fv->current_size == fv->max_size) {
        File_vec_scale_out(fv);
    }
    fv->ptr[fv->current_size] = f;
    fv->current_size++;
}

Global_rsc* Global_rsc_create() {
    Global_rsc* gr;
    gr = (Global_rsc*)malloc(sizeof(Global_rsc)*1);
    gr->chvv = Chvec_vec_create();
    gr->cplfv = Cplfile_vec_create();
    gr->fv = File_vec_create();
    gr->pcv = Pc_vec_create();
    gr->bf = Buffer_init();
    return gr;
}




//保留吗？
void end_Chvec_vecGC(Global_rsc* gr) {
    for(int i = 0; i <= gr->chvv->current_size; i++) {
        free(gr->chvv->cv[i].pc);
    }
    free(gr->chvv);
}


void File_vec_retrieve() {
    for(int i = 0;i<gr->fv->current_size;i++) {
        fclose(gr->fv->ptr[i]);
    }
}


void Global_rsc_retrieve() {
    File_vec_retrieve();
}


#endif
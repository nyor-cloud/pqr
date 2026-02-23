#ifndef _CPL_C_
#define _CPL_C_


#include"cplerr.h"
#include"global_rsc.h"

#include<errno.h>


Cplfile* Cplfile_init(const char* file_name) {
    Cplfile* cf = (Cplfile*)malloc(sizeof(Cplfile)*1);
    cf->finfo.file_name = file_name;
    cf->finfo.line_index = 0;
    if(!(cf->f = fopen(file_name,"r"))) {puts(file_name);puts(strerror(errno));cplerr("file open err",CPLERR_FILE_READ_ERR,cf);}
    cf->tv = Token_vec_create();
    
    File_vec_push(gr->fv,cf->f);

    return cf;
}


#endif
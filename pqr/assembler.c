#ifndef _ASSEMBLER_H_
#define _ASSEMBLER_H_
#include"base_declare.h"
#include"cpl.c"



FILE* out_file;
void start_asber(Global_rsc* gr) {
    if(!(out_file = fopen("out_file_asm","w"))) {
        Global_rsc_retrieve(gr);
        puts("out_file open err");
    }
    fwrite(".section .text\n    .global _start\n_start:\n",1,1,out_file);
}


void asm_write_lazy(char* pc){
    char* ppc = pc;
    while(*ppc != '\0') {
        fwrite(ppc,1,1,out_file);//来不及了就这个吧
        ppc++;
    }
}


//size 不包含\0
void asm_write(char* pc,int size) {
    fwrite(pc,size,1,out_file);
}


void end_asmer() {
    fwrite("    movl $60,%eax\n    xorl %rdi,%rdi",1,1,out_file);
}





#endif
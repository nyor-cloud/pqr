#ifndef _CPLERR_H_
#define _CPLERR_H_

#include"base_declare.h"
#include"cpl.h"
#include"global_rsc.h"

typedef enum {
    CPLERR_NOT_FINISHED,
    CPLERR_CPLERR_NOT_CORRECT_ARGV_INPUT,
    CPLERR_FILE_READ_ERR,
    CPLERR_GRAMMAR_MISTAKE,
    CPLERR_INTEGER_TOO_BIG,
    CPLERR_PARSER_ERR,
} cplerr_en;

char* cplerr_msg[] = {
    "NOT_FINISHED",
    "NOT_CORRECT_ARGV_INPUT",
    "FILE READ ERR",
    "GRAMMAR MISTAKE",
    "INTEGER_TOO_BIG",
    "PARSER_ERR",
};

noret cplerr(char* msg,cplerr_en et,Cplfile* cf) {
    fputs("Compile err:",stdout); puts(cplerr_msg[et]);
    printf("in file:%s  line: %ld\n",cf->finfo.file_name,cf->finfo.line_index);
    puts(msg);
    Global_rsc_retrieve();
    abort();
}


#endif
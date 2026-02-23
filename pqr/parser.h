#ifndef _PARSER_H_
#define _PARSER_H_

#include"anal_ch_fn.h"
#include"Chvec.c"
#include"pc_vec.h"

#include"token.h"






/*          来不及了，只能这样了😢          */
//              没有de过bug







typedef struct {
    Finfo finfo;
    Token_vec* tv;
    size_t forth_peek;
    size_t current_token_index;

} Parser;


//b:buf,show位数
char* int2pc(int i,int* b) {
    char* c;
    *b = int2asciis(c,i);
    c = malloc(*b+1);
    c[*b] = '\0';
    Pc_vec_push(gr->pcv,c);
    return c;
}

//不处理0,结果在ds中，位数由int返回，不含\0
int int2asciis(char* ds,int integer) {
    bool is_negative = false;
    int buf = 0;
    if(integer < 0) { is_negative = true; integer = -integer;ds[0] = '-';}
    for(int i=is_negative;integer>0;i++) {
        ds[i] = integer % 10 + '0';
        integer = integer / 10;
        buf++;
    }

    if(buf&1 == 1) {    //是否可以再优化以下呢,来不及拉！😢l两种情况是否可以合并？
                        //另外负数会有问题；
        for(int i = is_negative;i<=(buf+is_negative)/2-1;i++) {
            ds[i] = ds[i] ^ ds[buf+is_negative-1-i];
            ds[buf+is_negative-1-i] = ds[i] ^ ds[buf+is_negative-1-i];
            ds[i] = ds[i] ^ ds[buf+is_negative-1-i];
        }
    } else {
        for(int i = is_negative;i<=(buf+is_negative)/2;i++) {
            ds[i] = ds[i] ^ ds[buf+is_negative-1-i];
            ds[buf+is_negative-1-i] = ds[i] ^ ds[buf+is_negative-1-i];
            ds[i] = ds[i] ^ ds[buf+is_negative-1-i];
        }
    }
    
    return buf;
}

Parser* per;

Token* peek_token(Parser* per) {
    if(per->current_token_index+per->forth_peek + 1 == per->tv->max_size) {
        return NULL;
    }
    per->forth_peek++;
    return &(per->tv->ptr[per->current_token_index + per->forth_peek - 1]);
}

Token* fetch_token(Parser* per) {
    per->current_token_index++;
    if(per->current_token_index == per->tv->current_size) {
        return NULL;
    }
    return &(per->tv->ptr[per->current_token_index-1]);
}

int expect_token(Parser* per,token_ty ty) {
    if(per->tv->ptr[per->current_token_index+1].type == ty) {
        return true;
    }
    return false;
}

void assert_token(Parser* per,token_ty ty,Cplfile* cf) {
    if(per->tv->ptr[per->current_token_index+1].type != ty) {
        cplerr("assert need something else",CPLERR_GRAMMAR_MISTAKE,cf);
    }
}

void consume_token(Parser* per,int consume_number) {
    per->current_token_index += consume_number;
}

void Roll_back_peek_token(Parser* per,int roll_back_number,Cplfile* cf) {
    if(per->forth_peek<roll_back_number) {//之后去除掉？
        cplerr("roll back too more",CPLERR_PARSER_ERR,cf);
    }
    per->forth_peek -= roll_back_number;
}

void Roll_back_peek_token_all(Parser* per) {
    per->forth_peek = 0;
}


void gen_asm(Parser* per,Cplfile* cf) {


    int priority = 0;

LABLE2:
    Token* t = fetch_token(per);
    Token* t2;
    int buf;
    int buf2;
    switch(t->type){
        case(TKT_S_WORD):{
            buf = raw_search_in_raw_In_table(t->short_word[0],cf);
            if(priority == 0) {
                asm_write("    movl $",10);
                asm_write(int2pc(raw_In_table[buf].info.offset,&buf2),buf2);
                asm_write(",%eax\n",6);
                asm_write("    pushl (%ebp,%eax,4)\n",24);
            } else if(priority == 3) {
                asm_write("    movl $",10);
                asm_write(int2pc(raw_In_table[buf].info.offset,&buf2),buf2);
                asm_write(",%eax\n",6);
                asm_write("    movl (%ebp,%eax,4),%eax\n",24);
                asm_write("    popl %ebx\n",14);
                asm_write("    addl %eax,%ebx",18);
                asm_write("    pushl %eax",24);
                priority = 0;
            }
            
            goto LABLE2;
        }
        case(TKT_FUHAO_ADD):
            priority = 3;
            goto LABLE2;
        case(TKT_FUHAO_RBKUOHAO):
        return;
        default:
            cplerr("not finish",CPLERR_NOT_FINISHED,cf);
    }
    
}

typedef enum {// 之后完善
    WORD_TYPE_TYPE,
    WORD_TYPE_
}word_type;

typedef enum {
    INTYPE_VAR,
}Intype;

typedef struct {
    union{
        char s_word[16];
        struct{
            char buf[4];
            int length;
            char ptr[8];
        }long_word;
    } store;
    struct {
        Intype type;
        int index;//先是如此
        int offset;
    }info;//?
} Iden_node;//名字叫此？

int total_offset = 0;

Iden_node raw_In_table[512];//先只用s_word😀😬

int raw_In_current_index = 0;


//size包括\0大小
int raw_search_in_raw_In_table(char* pc,/*int size,*/Cplfile* cf) {
    int iuy = 0;
    while(pc[iuy]!='\0') {
        iuy++;
    }
    int size = iuy;
    if(size>16) {
        cplerr("not finish",CPLERR_NOT_FINISHED,cf);
    }
    for(int i = 0;i<raw_In_current_index;i++) {
        if(strcmp(pc,&(raw_In_table[i].store.s_word[0]))) {
            return i;
        }
    }
    return -1;
}

//两个都不包括\0
char* pc22pc(char* pc1,char* pc2,int size1,int size2) {
    char* p = malloc(size1+size2+1);
    memcpy(p,pc1,size1);
    memcpy(p+size1,pc2,size2);
    p[size1+size2+1] = '\0';
    Pc_vec_push(gr->pcv,p);
    return p;
}

void ASTcreate_block(Parser* per,Cplfile* cf/*,Symbol_table* parent_symbol_table*/) {
    Token* t;
    Token* t2;
    int buf;
    int wrap_level = 0;
    while(t = fetch_token(per)) {
        switch(t->type) {
            case(TKT_KEY_WORD):
                switch(t->key_word_e) {
                    case(KEY_WORD_R4):
                        t2 = fetch_token(per);
                        if(t2->type!=TKT_S_WORD){cplerr("not finish",CPLERR_NOT_FINISHED,cf);}
                        if((buf = raw_search_in_raw_In_table(&(t2->short_word[0]),cf)) ==-1) {
                            memcpy(&(raw_In_table[raw_In_current_index].store.s_word),&(t2->short_word[0]),16);
                            raw_In_table[raw_In_current_index].info.offset = total_offset;
                            total_offset+=4;
                            raw_In_current_index++;//来不及啊（哭鼻子）
                        } else {
                            cplerr("redeclare",CPLERR_NOT_FINISHED,cf);
                        }
                }
            case(TKT_L_WORD):
                cplerr("not finish",CPLERR_NOT_FINISHED,cf);
            case(TKT_S_WORD):
                
                if(buf = raw_search_in_raw_In_table((t->short_word[0]),cf)!=-1) {
                    t2 = peek_token(per);
                    int buf2;
                    if(t2->type == TKT_FUHAO_MAOHAO) {
                        gen_asm(per,cf);
                        asm_write("    movl $",10);
                        asm_write(int2pc(raw_In_table[buf].info.offset,buf2),buf2);
                        asm_write(",%ebx\n",6);
                        asm_write("    movl %eax,(%ebp,%ebx)\n",26);
                    } else {
                        cplerr("not finish",CPLERR_NOT_FINISHED,cf);
                    }
                    
                    
                } else {
                    cplerr("not finish",CPLERR_NOT_FINISHED,cf);
                }
        }
    }
}





int parsing(Global_rsc* gr,Parser* per,Cplfile* cf) {
    per = (Parser*)malloc(sizeof(Parser)*1);
    per->finfo.file_name = cf->finfo.file_name;
    per->finfo.line_index = 0;
    per->tv = cf->tv;
    per->forth_peek = 0;
    per->current_token_index = 0;
    //元信息处理

    //
    per->finfo.line_index++;
    Buffer* bf = gr->bf;
    while(bf->t = fetch_token(per)) {//创建静态资源
        switch(bf->t->type) {
            case(TKT_KEY_WORD):
            switch(bf->t->key_word_e) {
                case(KEY_WORD_MAIN):
                    puts("in main now");
                    if(!expect_token(per,TKT_FUHAO_LBKUOHAO)) {cplerr("need \'{\' after \"main\" ",CPLERR_GRAMMAR_MISTAKE,cf);}
                    ASTcreate_block(per,cf/*,NULL*/);//global_symbol_table
                    if(!expect_token(per,TKT_FUHAO_RBKUOHAO)) {cplerr("need \'}\' after ",CPLERR_GRAMMAR_MISTAKE,cf);}
                    break;
                default:
                    cplerr("parser static rsc creating\nplace1",CPLERR_NOT_FINISHED,cf);
            }
            case(TKT_ENTER)://😬🤓
                break;
            default:
                cplerr("parser static rsc creating\nplace2",CPLERR_NOT_FINISHED,cf);
        }
    }
    puts("parsing done");
    return 0;
}


#endif
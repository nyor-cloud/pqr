#ifndef _TOKEN_H_
#define _TOKEN_H_


#include"key_word.h"


typedef enum {
    TKT_ENTER,          
            

    TKT_S_WORD,
    TKT_L_WORD,

    TKT_V_INTEGER_B1,
    TKT_V_INTEGER_B2,
    TKT_V_INTEGER_B4,
    TKT_V_INTEGER_B8,




    TKT_VALUE_LITERAL_TEXT,

    TKT_FUHAO_LBKUOHAO,     // {
    TKT_FUHAO_RBKUOHAO,     // }

    TKT_FUHAO_EQ,           // = 
    TKT_FUHAO_GREATER_EQ,   // >=
    TKT_FUHAO_GREATER,      // >
    TKT_FUHAO_LESS_EQ,      // <=
    TKT_FUHAO_LESS,         // <


    TKT_FUHAO_MAOHAO,       // :

    TKT_FUHAO_ADD,          // +

    TKT_FUHAO_MINUS,        // -



    TKT_KEY_WORD,


    TKT_BOLANGXIAN,     /*~*/
    TKT_FANYINGHAO,     /*`*/
    TKT_GANTANHAO,      /*!*/
    TKT_ATHAO,          /*@*/
    TKT_JINGHAO,        /*#*/
    TKT_DOLLAR,         /*$*/
    TKT_BAIFENHAO,      /*%*/
    TKT_SHANGJIANHAO,   /*^*/
    TKT_ANDHAO,         /*&*/
    TKT_XINGHAO,        /* * */
    TKT_ZUOKUOHAO,      /*(*/
    TKT_YOUKUOHAO,      /*)*/
    TKT_JIANHAO,        /*-*/
    TKT_XIAHUAXIAN,     /*_*/
    TKT_JIAHAO,        /*+*/
    TKT_DENGYUHAO,      /*=*/

    TKT_ZUOZHONGKUOHAO, /*[*/
    TKT_YOUZHONGKUOHAO, /*]*/
    TKT_FENGEFU,        /*|*/
    TKT_FANXIEGANG,     /*\*/
    TKT_FENHAO,         /*;*/
    TKT_SHUANGYINGHAO,  /*"*/
    TKT_DANYINGAHO,     /*'*/
    TKT_DOUHAO,          /*,*/
    TKT_DIANHAO,        /*.*/
    TKT_WENHAO,         /*?*/
    TKT_XIEGANG,        /*/*/


    TKT_NULL
} token_ty;


#define SHORT_WORD_MAX_SIZE 16

typedef struct Token{
    token_ty type;
    union {
        char short_word[16];
        char* long_word;
        size_t counter;
        size_t integer;
        double float_number;
        key_word_en key_word_e;
    };
} Token;



typedef struct Token_vec{
    size_t current_size;
    size_t max_size;
    Token* ptr;

} Token_vec;

Token_vec* Token_vec_create() {
    Token_vec* tv = (Token_vec*)malloc(sizeof(Token_vec)*1);
    tv->ptr= (Token*)malloc(sizeof(Token)*1024);
    tv->current_size = 0;
    tv->max_size  = 1024; 
    return tv;
}


static void Token_vec_scale_out(Token_vec* tv) {
    Token* tp;
    tp = (Token*)malloc(sizeof(Token)*(tv->max_size<<1));
    memcpy(tp,tv->ptr,tv->max_size*sizeof(Token));
    free(tv->ptr);
    tv->ptr = tp;
    tv->max_size=tv->max_size<<1;
}


Token_vec* Token_vec_push(Token_vec* tv,Token* t) {
    if(tv->current_size + 1 == tv->max_size) {
        Token_vec_scale_out(tv);
    }
    tv->ptr[tv->current_size] = *t;
    tv->current_size++;
    return tv;
}


#endif

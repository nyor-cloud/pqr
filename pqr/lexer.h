#ifndef _LEXER_H_
#define _LEXER_H_


#include"anal_ch_fn.h"
#include"Chvec.c"
#include"pc_vec.h"

//size包括\0
char* chvec_save_as_another(char* c,int size) {
    char* b = (char*)malloc(sizeof(char)*(size));
    memcpy(b,c,size);
    return b;
}

typedef struct {

} Lexer;

char fuhao[][3] = {
    "{",
    "}",
    "=",
    ">=",
    ">",
    "<=",
    "<",
    ":",
    "+",
    "-",

};


void print_token(Token* t_input) {
    Token t = *t_input;
        switch(t.type){
        case(TKT_ENTER):
            printf("\nENTER %ld\n",t.counter);
            break;
        case(TKT_S_WORD):
            printf("%s\t",&t.short_word[0]);
            break;
        case(TKT_L_WORD):
            printf("%s\t",t.long_word);
            break;
        case(TKT_V_INTEGER_B4):
            printf("%ld\t",t.integer);
            break;

        case(TKT_FUHAO_LBKUOHAO):
        case(TKT_FUHAO_RBKUOHAO):    
        case(TKT_FUHAO_EQ):     
        case(TKT_FUHAO_GREATER_EQ):   
        case(TKT_FUHAO_GREATER):  
        case(TKT_FUHAO_LESS_EQ):     
        case(TKT_FUHAO_LESS):     
        case(TKT_FUHAO_MAOHAO):
        case(TKT_FUHAO_ADD):      
        case(TKT_FUHAO_MINUS):        
            fputs(fuhao[t.type-TKT_FUHAO_LBKUOHAO],stdout);
            fputs("\t",stdout);
            break;
        case(TKT_KEY_WORD):
            fputs(keyword[t.key_word_e],stdout);
            fputs("\t",stdout);
        
            break;
        default:
            printf("not yet\t");
        break;
    }
}


void print_tokens(Token_vec* tv) {   //!!!待完善

    for(int i = 0; i < tv->current_size;i++) {
        print_token(&(tv->ptr[i]));
    }
    printf("\ndone\n");
}

int lexing(Global_rsc* gr,Cplfile* cf) {

    //元信息处理

    //
    Buffer* bf = gr->bf;
    Token_vec* tv = cf->tv;

    int rc;
    cf->finfo.line_index++;
    while ((rc = getc(cf->f)) != EOF) {

    START_LOOP:

    if(is_digit(rc)) {
        clear_Chvec(bf->cv);
        bf->t->type = TKT_V_INTEGER_B4;    //细分再调节

        do {
            Chvec_push_ch(bf->cv,rc);
        }
        while(is_digit(rc = getc(cf->f)));
        if(is_normal_character(rc)) {
            cplerr("norm character can't follow number",CPLERR_GRAMMAR_MISTAKE,cf);
        }
        if(rc != ' '){ ungetc(rc,cf->f);}
        
        Chvec_push_0(bf->cv);
        bf->t->integer = Chvec2i(bf->cv,cf);

    } else if(is_normal_character(rc)) {
        gr->short_word_counter = 0;
        bf->t->type = TKT_S_WORD;

        do {
            bf->t->short_word[gr->short_word_counter] = rc;
            gr->short_word_counter++;
        }
        while(is_normal_character(rc = getc(cf->f)) && gr->short_word_counter <SHORT_WORD_MAX_SIZE-1);
        
        //已经读了15字节或下一个不是norm_ch，判断之后
        if(gr->short_word_counter == SHORT_WORD_MAX_SIZE-1) {
            //读了15字节
            if(is_normal_character(rc)) {
                    //后面还有，使用L_WORD
                bf->t->type = TKT_L_WORD;
                Chvec_fresh_with_pc(bf->cv, &(bf->t->short_word[0]),SHORT_WORD_MAX_SIZE-1);

                while(is_normal_character(rc = getc(cf->f))) {
                    Chvec_push_ch(bf->cv,rc);
                }

                Chvec_push_0(bf->cv);
                bf->t->long_word = chvec_save_as_another(bf->cv->pc,bf->cv->current_size);
                Pc_vec_push(gr->pcv,bf->t->long_word);

            } else {
                //正好15字节
                bf->t->short_word[SHORT_WORD_MAX_SIZE-1] = '\0';
                if(!is_space(rc)){ungetc(rc,cf->f);}
            }
        } else {//不到15字节，直接处理并保存
            bf->t->short_word[gr->short_word_counter] = '\0';//current working
            if(!is_space(rc)){ungetc(rc,cf->f);}
            //进行是否为关键词判断
            if(gr->buf = key_word_no(&(bf->t->short_word[0]))) {
                bf->t->type = TKT_KEY_WORD;
                bf->t->key_word_e = gr->buf;
            }


        }
    } else if(is_space_or_tab(rc)) {

        while(is_space_or_tab( rc = getc(cf->f)));
        //多拿的那个在rc里直接被下个循环处理
        goto START_LOOP;

    } else if(is_enter(rc)) {

        bf->t->type = TKT_ENTER;
        cf->finfo.line_index++;
        bf->t->counter = 1;
        while(is_s_e_t(rc = getc(cf->f))) {
            if(is_enter(rc)) {
                bf->t->counter++;
                cf->finfo.line_index++;
            }
        }
        if(!is_space(rc)){ungetc(rc,cf->f);}

    } else if(is_fuhao(rc)) {
    switch(rc) {
        case('~'):
            bf->t->type = TKT_BOLANGXIAN;
            cplerr("not done",CPLERR_NOT_FINISHED,cf);
            break;

        case('`'):
            bf->t->type = TKT_FANYINGHAO;
            cplerr("not done",CPLERR_NOT_FINISHED,cf);
            break;

        case('!'):
            bf->t->type = TKT_GANTANHAO;
            cplerr("not done",CPLERR_NOT_FINISHED,cf);
            break;

        case('@'):
            bf->t->type = TKT_ATHAO;
            cplerr("not done",CPLERR_NOT_FINISHED,cf);
            break;

        case('#'):
            bf->t->type = TKT_JINGHAO;
            cplerr("not done",CPLERR_NOT_FINISHED,cf);
            break;

        case('$'):
            bf->t->type = TKT_DOLLAR;
            cplerr("not done",CPLERR_NOT_FINISHED,cf);
            break;

        case('%'):
            bf->t->type = TKT_BAIFENHAO;
            cplerr("not done",CPLERR_NOT_FINISHED,cf);
            break;

        case('^'):
            bf->t->type = TKT_SHANGJIANHAO;
            cplerr("not done",CPLERR_NOT_FINISHED,cf);
            break;

        case('&'):
            bf->t->type = TKT_ANDHAO;
            cplerr("not done",CPLERR_NOT_FINISHED,cf);
            break;

        case('*'):
            bf->t->type = TKT_XINGHAO;
            cplerr("not done",CPLERR_NOT_FINISHED,cf);
            break;

        case('('):
            bf->t->type = TKT_ZUOKUOHAO;
            cplerr("not done",CPLERR_NOT_FINISHED,cf);
            break;

        case(')'):
            bf->t->type = TKT_YOUKUOHAO;
            cplerr("not done",CPLERR_NOT_FINISHED,cf);
            break;
        //'_'视为一般字符
        case('-'):
            bf->t->type = TKT_JIANHAO;
            break;

        case('+'):
            bf->t->type = TKT_JIAHAO;
            break;

        case('='):
            bf->t->type = TKT_DENGYUHAO;
            break;

        case('{'):
            bf->t->type = TKT_FUHAO_LBKUOHAO;
            break;

        case('}'):
            bf->t->type = TKT_FUHAO_RBKUOHAO;
            break;

        case('['):
            bf->t->type = TKT_ZUOZHONGKUOHAO;
            cplerr("not done",CPLERR_NOT_FINISHED,cf);
            break;

        case(']'):
            bf->t->type = TKT_YOUZHONGKUOHAO;
            cplerr("not done",CPLERR_NOT_FINISHED,cf);
            break;

        case('|'):
            bf->t->type = TKT_FENGEFU;
            cplerr("not done",CPLERR_NOT_FINISHED,cf);
            break;

        case('\\'):
            bf->t->type = TKT_FANXIEGANG;
            cplerr("not done",CPLERR_NOT_FINISHED,cf);
            break;

        case(':'):
            bf->t->type = TKT_FUHAO_MAOHAO;
            break;

        case(';'):
            bf->t->type = TKT_FENHAO;
            cplerr("not done",CPLERR_NOT_FINISHED,cf);
            break;

        case('"'):
            bf->t->type = TKT_SHUANGYINGHAO;
            cplerr("not done",CPLERR_NOT_FINISHED,cf);
            break;

        case('\''):
            bf->t->type = TKT_DANYINGAHO;
            cplerr("not done",CPLERR_NOT_FINISHED,cf);
            break;

        case('<'):
            if((rc = getc(cf->f)) == '=') {
                bf->t->type = TKT_FUHAO_LESS_EQ;
            }
            if(!is_space(rc)) {ungetc(rc,cf->f);}
            bf->t->type = TKT_FUHAO_LESS;
            break;

        case('>'):
            if((rc = getc(cf->f)) == '=') {
                bf->t->type = TKT_FUHAO_GREATER_EQ;
            }
            if(!is_space(rc)) {ungetc(rc,cf->f);}
            bf->t->type = TKT_FUHAO_GREATER;
            break;

        case(','):
            bf->t->type = TKT_DOUHAO;
            cplerr("not done",CPLERR_NOT_FINISHED,cf);
            break;

        case('.'):
            bf->t->type = TKT_DIANHAO;
            cplerr("not done",CPLERR_NOT_FINISHED,cf);
            break;

        case('?'):
            bf->t->type = TKT_WENHAO;
            cplerr("not done",CPLERR_NOT_FINISHED,cf);
            break;

        case('/'):
            bf->t->type = TKT_XIEGANG;
            cplerr("not done",CPLERR_NOT_FINISHED,cf);
            break;
    }//end switch
    
    }//end if is_fuhao() 
    
    Token_vec_push(tv,bf->t);
    }//end while()


    if (feof(cf->f)) {
        printf("文件读取结束\n");
    } else if (ferror(cf->f)) {
        printf("读取发生错误\n");
    }
    print_tokens(tv);
    
    return 0;

}



#endif
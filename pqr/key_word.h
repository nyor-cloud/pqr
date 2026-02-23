#ifndef _KEY_WORD_H_
#define _KEY_WORD_H_

#include"base_declare.h"

char keyword[][8] = {
    "invalid",
    "main",
    "if",
    "elif",
    "else",
    "r4"
};

typedef enum {
    KEY_WORD_NOT_A_KEY_WORD,
    KEY_WORD_MAIN,
    KEY_WORD_IF,
    KEY_WORD_ELIF,
    KEY_WORD_ELSE,


    KEY_WORD_R4,


    KEY_WORD_ENUM,//还不实现

    KEY_WORD_STRUC,//还不实现
} key_word_en;

int key_word_no(char* c) {//用dispatch table快速运算，查找分支
    switch(c[0]) {
    case('e'):
        switch(c[1]){
            case('l'):
                if(c[2] == 'i' && c[3] == 'f' && c[4] == '\0') {
                    puts("ELIF");return KEY_WORD_ELIF;//test
                }
                else if(c[2] == 's' && c[3] == 'e' && c[4] == '\0') {
                    puts("ELSE");return KEY_WORD_ELSE;//test
                }
        }
        break;
    case('i'):
        if(c[1] == 'f' && c[2] == '\0') {
            puts("IF");return KEY_WORD_IF;
        }
        break;
    case('m'):
        if(c[1] == 'a' && c[2] == 'i' && c[3] == 'n' && c[4] == '\0') {
            puts("MAIN");return KEY_WORD_MAIN;
        }
        break;
    case('r'):
        if(c[1] == '4' && c[2] == '\0') {
            puts("R4");return KEY_WORD_R4;
        }
        break;
    }
    return KEY_WORD_NOT_A_KEY_WORD;
}
#endif
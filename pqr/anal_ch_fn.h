#ifndef _ANAL_CH_FN_H_
#define _ANAL_CH_FN_H_

#include"base_declare.h"

bool is_space(const int c) {
    return c == 32;
}

bool is_space_or_tab(const int c) {
    return c == 32 || c == 9;
}

bool is_semi(const int c) {
    return c == 59;
}

bool is_enter(const int c) {
    return c == 10;
}

bool is_s_e_t(const int c) { // is space or enter or tab
    return is_space_or_tab(c) || is_enter(c);
}

bool is_digit(const int c) {
    return 48 <= c && c <= 57;
}

bool is_control_character(const int c) { // pt语言里的如！@之类的字符
    return c != 95 && (c <= 126 && c >= 123 || c <= 96 && c >= 91 || c <= 64 && c >= 58 || c <= 47 && c >= 33);
}//95: '_' 

bool is_fuhao(const char c) {
    return c != 95 && (c <= 126 && c >= 123 || c <= 96 && c >= 91 || c <= 64 && c >= 58 || c <= 47 && c >= 33);
}//除了_的，所有键盘上，非字母数字的符号

bool is_unprintable_character(const int c) { // except space tab enter
    return (c <= 31 || c == 127) && c != 10 && c != 9;
}

bool is_normal_character(const int c) {
    return (!(is_control_character(c) || is_s_e_t(c) || is_unprintable_character(c))) && (c != -1);
}


#endif
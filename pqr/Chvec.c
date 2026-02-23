#ifndef _CHVEC_C_
#define _CHVEC_C_


#include"Chvec_vec.h"
#include"cpl.c"

//检查范围逻辑区间补全！！！
int Chvec2i(Chvec* cv,Cplfile* cf) {     //细分完善

    size_t temp;

    if(cv->current_size>17) { //超出了size_t范围（实际可以更大一些，这是粗略的判断）
        cplerr("the number maybe too big",CPLERR_INTEGER_TOO_BIG,cf);
    }
    if (sscanf(cv->pc, "%lu", &temp) != 1) {
        return 0;  // 转换失败
    }
    if(temp>0xffffffff){
        cplerr("the number maybe too big for a int to carry",CPLERR_INTEGER_TOO_BIG,cf);
    }
    return (int)temp;
}


#endif
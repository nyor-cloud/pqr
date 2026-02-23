#include"base_declare.h"

//size包括了\0的大小
int pcAs2hash(const char* pc,int size) {
    int h = size^0xaaaaaaaa;
    for(;size > 0;size--) {
        h = ~(h ^ ((h<<2)+(h>>5)+pc[size-1]));
    }
    return h;
}

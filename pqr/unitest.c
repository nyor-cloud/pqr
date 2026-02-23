#include"base_declare.h"




int int2asciis(char* ds,int integer) {
    bool is_negative = false;
    int buf = 0;
    if(integer < 0) { is_negative = true; integer = -integer;ds[0] = '-';}
    for(int i=is_negative;integer>0;i++) {
        ds[i] = integer % 10 + '0';
        integer = integer / 10;
        buf++;
    }

    if(buf&1 == 1) {    //是否可以再优化以下呢,来不及拉！😢,l两种情况是否可以合并？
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
int main() {
    
    char a[20];
    
    a[int2asciis(&(a[0]),-1234567)] = '\0';
    puts(&(a[0]));
    return 0;
}

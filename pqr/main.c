

#include"lexer.h"
#include"parser.h"

#include"assembler.c"

int main() {
    gr = Global_rsc_create();
    Cplfile* cf = Cplfile_init("pqr/a.pqr");
    start_asber(gr);//来不及了
    lexing(gr,cf);
    parsing(gr,per,cf);
    end_asmer();//来不及了
    Global_rsc_retrieve();
}





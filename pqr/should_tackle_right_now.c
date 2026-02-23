#include"base_declare.h"


#include"hash.c"



//如是？
#define N1_HASH_BUCKET_SIZE 17
#define N2_HASH_TABLE_SIZE 59
#define N3_HASH_TABLE_SIZE 157
#define N4_HASH_TABLE_SIZE 499
#define N5_HASH_TABLE_SIZE 2731
#define N6_HASH_TABLE_SIZE 10007



typedef struct {
    union{
        char s_word[16];
        struct{
            char buf[4];
            int length;
            char ptr[8];
        }long_word;
    } store;
} Iden_node;

typedef struct Iden_hlist_node {
    Iden_hlist_node* next;
    Iden_node self;
} Iden_hlist_node;

typedef struct Iden_hlist {
    uint64_t current_size;
    Iden_hlist_node* first_node;
} Iden_hlist;


typedef struct {
    uint64_t s_cur_buckert_size;
    Iden_hlist* s_iden_hlist;
} s_Iden_table;

typedef struct {
    uint64_t l_cur_buckert_size;
    Iden_hlist* l_iden_hlist;
} l_Iden_table;

typedef struct {
    s_Iden_table* s_Itable;
    l_Iden_table* l_Itable;
    Symbol_table* parent_table;

} Symbol_table;


Symbol_table* Symbol_table_creat(Symbol_table* parent_table) {
    Symbol_table* st = (Symbol_table*)malloc(sizeof(Symbol_table)*1);
    st->parent_table = parent_table;
    //hash表的创建

    //分配的优化
    st->s_iden_hlist = (Iden_hlist**)calloc(N1_HASH_BUCKET_SIZE+1,8);
    st->l_iden_hlist = (Iden_hlist**)calloc(N1_HASH_BUCKET_SIZE+1,8);
    for(int i = 0;i<N1_HASH_BUCKET_SIZE;i++) {
        st->s_iden_hlist[i] = ca
    }
    
    st->s_iden_hlist[0]
    st->l_cur_buckert_size = N1_HASH_BUCKET_SIZE;
    st->s_cur_buckert_size = N1_HASH_BUCKET_SIZE;
    return st;
}


int s_Iden_store(Symbol_table* st,char* pc,uint32_t size) {
    int i = pcAs2hash(pc,size);
    int bucket_index = i % st->s_cur_buckert_size;
    
}

int l_Iden_store() {

}

int s_Iden_search() {

}

int l_Iden_search() {

}




void print_Symbol_table(Symbol_table* st) {
    bool running = true;
    int i = 0;
    Iden_hlist_node* n1 = st->l_iden_hlist[0]->first_node;
    Iden_hlist_node* n2 = st->s_iden_hlist[0]->first_node;
    while(running) {//执行上可以优化下，非关键，先跳过
        fputs(n1->store.long_word.ptr,stdout);
        if(n1->next != NULL){
            n1 = n1->next;
        } else {
            if(i<st->l_cur_buckert_size) {
                i++;
            } else {
                running = false;
            }
        }
    }
    running = true;
    i = 0;
    while(running) {//执行上可以优化下，非关键，先跳过
        fputs(&(n2->store.s_word[0]),stdout);
        if(n2->next != NULL){
            n2 = n2->next;
        } else {
            if(i<st->s_cur_buckert_size) {
                i++;
            } else {
                running = false;
            }
        }
    }
    
}

int main() {
    Symbol_table* st = Symbol_table_creat(NULL);
    s_Iden_store("10000",6);

    return 0;
}
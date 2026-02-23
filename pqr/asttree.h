#ifndef _ASTTREE_H_
#define _ASTTREE_H_

#include"base_declare.h"

void* alc(size_t size) {
    return malloc(size);
}

typedef enum {
    EXPR_OP_EQ,           // = 
    EXPR_OP_GREATER_EQ,   // >=
    EXPR_OP_GREATER,      // >
    EXPR_OP_LESS_EQ,      // <=
    EXPR_OP_LESS,         // <


    EXPR_OP_MAOHAO,       // :

    EXPR_OP_ADD,          // +

    EXPR_OP_MINUS,        // -
} expr_op;

typedef enum {
    EXPR_LITERAL_VALUE,
    EXPR_FNCALL,
    EXPR_EXPR,
} expr_en;

typedef struct {

} Callinfo;

typedef struct ASTExpr{
    expr_en type;
    union {
        size_t integer;
        double float_number;
        struct {
            expr_en op_type;
            ASTExpr* first_expr;
            ASTExpr* second_expr;
        }binary_operation;
        struct {
            expr_en op_type;
            ASTExpr* expr;
        }mono_operation;


    };
} ASTExpr;

typedef struct {

} ASTBlock;//包含if这样的控制流吗？


typedef struct {
    
} ASTFn;

typedef struct {
    ASTFn fn;
} ASTMainFn;



#endif
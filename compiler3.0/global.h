#ifndef GLOBAL_H
#define GLOBAL_H

#include "types.h"

// AST节点结构的完整定义
struct ASTNode {
    NodeType type;
    DataType data_type;
    const char* name;
    int int_value;
    const char* op;
    struct ASTNode* left;
    struct ASTNode* right;
    struct ASTNode* cond;
    struct ASTNode* body;
    struct ASTNode* else_body;
    struct ASTNode* init;
    struct ASTNode* step;
    struct ASTNode* next;
};

#endif
#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// 基本类型定义
typedef enum {
    TYPE_INT,
    TYPE_BOOL,
    TYPE_VOID
} DataType;

// AST节点类型定义
typedef enum {
    NODE_PROGRAM,
    NODE_DECL,
    NODE_ASSIGN,
    NODE_IF,
    NODE_WHILE,
    NODE_FOR,
    NODE_INPUT,
    NODE_OUTPUT,
    NODE_BINOP,
    NODE_UNOP,
    NODE_INT,
    NODE_ID,
    NODE_COMPOUND
} NodeType;

// AST节点结构
typedef struct ASTNode {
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
} ASTNode;

// 声明全局变量
extern int yylineno;
extern char* yytext;
extern FILE* yyin;
extern int error_count;
extern ASTNode* program_node;

// Flex/Bison函数声明
int yylex(void);
int yyparse(void);
void yyerror(const char* s);

#endif
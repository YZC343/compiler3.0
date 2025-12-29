#ifndef TYPES_H
#define TYPES_H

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

// AST节点结构（前置声明）
typedef struct ASTNode ASTNode;

// 四元式结构（前置声明）
typedef struct Quad Quad;
typedef struct QuadList QuadList;

// 符号表结构（前置声明）
typedef struct Symbol Symbol;
typedef struct SymbolTable SymbolTable;

#endif
#ifndef COMPILER_H
#define COMPILER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// 包含 global.h 以获取完整的 ASTNode 定义
#include "global.h"

// 注意：不再需要前置声明，因为 global.h 已经包含了完整的 ASTNode 定义

// 声明外部全局变量
extern int yylineno;
extern char* yytext;
extern FILE* yyin;
extern int error_count;
extern ASTNode* program_node;

// 其他前置声明
typedef struct SymbolTable SymbolTable;
typedef struct QuadList QuadList;

// 声明其他模块的全局变量
extern SymbolTable symbol_table;
extern QuadList quad_list;
extern int temp_counter;

// Flex/Bison函数声明
int yylex(void);
int yyparse(void);
void yyerror(const char* s);

// 函数声明
void init_symbol_table(void);
void print_symbol_table(void);
void gen_quad(const char* op, const char* arg1, const char* arg2, const char* result);
void print_quads(void);
const char* new_temp(void);
void reset_temp(void);
void optimize_quads(void);

#endif
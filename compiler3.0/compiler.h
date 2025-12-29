#ifndef COMPILER_H
#define COMPILER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "ast.h"  // 包含 ast.h
#include "symbol.h"  // 包含 symbol.h
#include "quads.h"  // 包含 quads.h

// 全局变量声明
extern int yylineno;
extern char* yytext;
extern FILE* yyin;
extern int yylex(void);
extern int yyparse(void);
extern void yyerror(const char* s);

// 符号表管理
void init_symbol_table();
int add_symbol(const char* name, DataType type);
int lookup_symbol(const char* name);
void print_symbol_table();

// 四元式管理
void gen_quad(const char* op, const char* arg1, const char* arg2, const char* result);
void print_quads();

// 类型检查函数
int type_check(const char* op, int type1, int type2);

// 优化函数
void optimize_quads();

#endif
#ifndef SYMBOL_H
#define SYMBOL_H

#include "ast.h"  // 包含 ast.h 以获取 DataType 定义

#define MAX_SYMBOLS 1000

typedef struct Symbol {
    char* name;
    DataType type;
    int scope;
    int initialized;
    int used;
    int address;  // 内存地址或临时变量编号
} Symbol;

typedef struct SymbolTable {
    Symbol symbols[MAX_SYMBOLS];
    int count;
    int scope_level;
} SymbolTable;

void init_symbol_table();
int add_symbol(const char* name, DataType type);
int lookup_symbol(const char* name);
void enter_scope();
void exit_scope();
void print_symbol_table();

#endif
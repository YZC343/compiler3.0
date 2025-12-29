#ifndef SYMBOL_H
#define SYMBOL_H

// 修改这行：包含 global.h 而不是 types.h
#include "global.h"

#define MAX_SYMBOLS 1000

// 符号结构定义
struct Symbol {
    char* name;
    DataType type;
    int scope;
    int initialized;
    int used;
    int address;
};

// 符号表结构定义
struct SymbolTable {
    Symbol symbols[MAX_SYMBOLS];
    int count;
    int scope_level;
};

// 函数声明
void init_symbol_table(void);
int add_symbol(const char* name, DataType type);
int lookup_symbol(const char* name);
void print_symbol_table(void);

#endif
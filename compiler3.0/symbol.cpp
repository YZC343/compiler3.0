#include "symbol.h"
#include <iostream>
#include <cstring>

// 定义全局符号表实例
SymbolTable symbol_table;  // 这里定义

// 辅助函数：复制字符串
char* copy_string(const char* src) {
    if (!src) return nullptr;
    char* dst = (char*)malloc(strlen(src) + 1);
    if (dst) {
        strcpy(dst, src);
    }
    return dst;
}

void init_symbol_table() {
    symbol_table.count = 0;
    symbol_table.scope_level = 0;
}

int add_symbol(const char* name, DataType type) {
    if (symbol_table.count >= MAX_SYMBOLS) {
        std::cerr << "Error: Symbol table full" << std::endl;
        return -1;
    }

    // 检查是否已存在
    for (int i = 0; i < symbol_table.count; i++) {
        if (strcmp(symbol_table.symbols[i].name, name) == 0 &&
            symbol_table.symbols[i].scope == symbol_table.scope_level) {
            std::cerr << "Error: Symbol '" << name << "' already declared in current scope" << std::endl;
            return -1;
        }
    }

    // 添加新符号
    Symbol* sym = &symbol_table.symbols[symbol_table.count];
    sym->name = copy_string(name);
    sym->type = type;
    sym->scope = symbol_table.scope_level;
    sym->initialized = 0;
    sym->used = 0;
    sym->address = symbol_table.count;

    symbol_table.count++;
    return symbol_table.count - 1;
}

int lookup_symbol(const char* name) {
    // 从当前作用域开始查找，向外层作用域搜索
    for (int scope = symbol_table.scope_level; scope >= 0; scope--) {
        for (int i = 0; i < symbol_table.count; i++) {
            if (symbol_table.symbols[i].scope == scope &&
                strcmp(symbol_table.symbols[i].name, name) == 0) {
                symbol_table.symbols[i].used = 1;
                return i;
            }
        }
    }

    std::cerr << "Error: Undefined symbol '" << name << "'" << std::endl;
    return -1;
}

void print_symbol_table() {
    std::cout << "Index\tName\tType\tScope\tInit\tUsed\tAddress" << std::endl;
    std::cout << "-------------------------------------------------------" << std::endl;

    for (int i = 0; i < symbol_table.count; i++) {
        Symbol* sym = &symbol_table.symbols[i];
        const char* type_str = "int";

        std::cout << i << "\t"
                  << sym->name << "\t"
                  << type_str << "\t"
                  << sym->scope << "\t"
                  << sym->initialized << "\t"
                  << sym->used << "\t"
                  << sym->address << std::endl;
    }
}
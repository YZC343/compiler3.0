#include "compiler.h"
#include "ast.h"
#include "symbol.h"
#include "quads.h"
#include <iostream>
#include <fstream>

// 全局变量声明（在flex和bison生成的文件中定义）
extern int yylineno;
extern char* yytext;
extern FILE* yyin;

// 我们的全局变量定义
int error_count = 0;

// 符号表实例
SymbolTable symbol_table;

// 四元式列表
QuadList quad_list;

// 临时变量计数器
int temp_counter = 0;

// 添加字符串复制辅助函数
char* copy_string(const char* src) {
    if (!src) return nullptr;
    char* dst = (char*)malloc(strlen(src) + 1);
    strcpy(dst, src);
    return dst;
}

int main(int argc, char** argv) {
    // ... (main函数保持不变)
}

// 修改gen_quad函数
void gen_quad(const char* op, const char* arg1, const char* arg2, const char* result) {
    if (quad_list.count >= MAX_QUADS) {
        std::cerr << "Error: Quad list full" << std::endl;
        return;
    }

    Quad* q = &quad_list.quads[quad_list.count];
    q->op = op ? copy_string(op) : copy_string("");
    q->arg1 = arg1 ? copy_string(arg1) : copy_string("");
    q->arg2 = arg2 ? copy_string(arg2) : copy_string("");
    q->result = result ? copy_string(result) : copy_string("");
    q->block = 0;  // 基本块编号
    q->line = yylineno;

    quad_list.count++;
}

// 修改add_symbol函数
int add_symbol(const char* name, DataType type) {
    // 如果符号表满了，返回-1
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
    sym->address = symbol_table.count;  // 简单分配地址

    symbol_table.count++;
    return symbol_table.count - 1; // 返回符号的索引
}

// 修改lookup_symbol函数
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

// 修改type_check函数
int type_check(const char* op, int type1, int type2) {
    // 简化版本：只检查类型是否匹配
    if (type1 != type2) {
        std::cerr << "Error: Type mismatch in operation '" << op << "'" << std::endl;
        return -1;
    }
    return 0;
}

// 修改optimize_quads函数中的字符串比较
void optimize_quads() {
    for (int i = 0; i < quad_list.count; i++) {
        Quad* q = &quad_list.quads[i];

        // 检查是否是两个常量的运算
        if (q->arg1 && q->arg2 &&
            isdigit(q->arg1[0]) && isdigit(q->arg2[0])) {
            // ... 常量折叠逻辑
        }

        // 代数化简
        if (q->op && strcmp(q->op, "*") == 0) {
            if (q->arg1 && strcmp(q->arg1, "1") == 0) {
                // ... 化简逻辑
            }
        }
    }
}

// 修改new_temp函数
const char* new_temp() {
    char* temp = (char*)malloc(10);
    sprintf(temp, "t%d", temp_counter++);
    return temp;
}

// ... 其他函数也需要相应修改
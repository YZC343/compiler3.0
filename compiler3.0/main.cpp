#include "compiler.h"
#include "ast.h"
#include "symbol.h"
#include "quads.h"
#include <iostream>
#include <fstream>

// 全局变量定义
int error_count = 0;

// 注意：其他变量(yyin, yylineno, yytext, program_node)在Flex/Bison生成的文件中定义
// symbol_table, quad_list, temp_counter在各自的.cpp文件中定义

// 添加辅助函数计算AST节点数
int count_ast_nodes(ASTNode* node) {
    if (!node) return 0;
    int count = 1;
    count += count_ast_nodes(node->left);
    count += count_ast_nodes(node->right);
    count += count_ast_nodes(node->cond);
    count += count_ast_nodes(node->body);
    count += count_ast_nodes(node->else_body);
    count += count_ast_nodes(node->init);
    count += count_ast_nodes(node->step);
    count += count_ast_nodes(node->next);
    return count;
}

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>" << std::endl;
        return 1;
    }

    // 打开输入文件
    yyin = fopen(argv[1], "r");
    if (!yyin) {
        std::cerr << "Error: Cannot open file " << argv[1] << std::endl;
        return 1;
    }

    // 初始化
    init_symbol_table();
    reset_temp();

    std::cout << "Starting compilation..." << std::endl;
    std::cout << "========================" << std::endl;

    // 词法分析和语法分析
    if (yyparse() == 0 && error_count == 0) {
        std::cout << "\nCompilation successful!" << std::endl;

        // 添加调试
        std::cout << "\nDebug AST structure:" << std::endl;
        if (program_node) {
            std::cout << "Root node type: " << program_node->type << std::endl;
            if (program_node->left) {
                std::cout << "Left child (declarations) exists" << std::endl;
            }
            if (program_node->right) {
                std::cout << "Right child (statements) exists" << std::endl;
            }
        }

        // 打印AST
        if (program_node) {
            //std::cout << "\nTotal AST nodes: " << count_ast_nodes(program_node) << std::endl;
            std::cout << "\nAbstract Syntax Tree:" << std::endl;
            print_ast(program_node, 0);
        }

        // 打印符号表
        std::cout << "\nSymbol Table:" << std::endl;
        print_symbol_table();

        // 打印四元式
        std::cout << "\nGenerated Quads:" << std::endl;
        print_quads();

        // 优化四元式
        std::cout << "\nOptimizing quads..." << std::endl;
        optimize_quads();

        // 打印优化后的四元式
        std::cout << "\nOptimized Quads:" << std::endl;
        print_quads();

        // 释放内存
        if (program_node) {
            free_ast(program_node);
        }
    } else {
        std::cout << "\nCompilation failed with " << error_count << " error(s)." << std::endl;
    }

    fclose(yyin);
    return 0;
}
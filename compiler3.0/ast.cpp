#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"
#include "global.h"

// 辅助函数：复制字符串
static char* copy_string(const char* src) {
    if (!src) return nullptr;
    char* dst = (char*)malloc(strlen(src) + 1);
    if (dst) {
        strcpy(dst, src);
    }
    return dst;
}

// AST创建函数实现
ASTNode* create_program_node(ASTNode* declarations, ASTNode* statements) {
    ASTNode* node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_PROGRAM;
    node->data_type = TYPE_VOID;
    node->left = declarations;
    node->right = statements;
    node->next = nullptr;
    return node;
}

ASTNode* create_decl_node(const char* name, DataType type) {
    ASTNode* node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_DECL;
    node->data_type = type;
    node->name = copy_string(name);
    node->next = nullptr;
    return node;
}

ASTNode* create_assign_node(const char* name, ASTNode* expr) {
    ASTNode* node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_ASSIGN;
    node->data_type = expr ? expr->data_type : TYPE_INT;
    node->name = copy_string(name);
    node->left = expr;
    node->next = nullptr;
    return node;
}

ASTNode* create_binop_node(const char* op, ASTNode* left, ASTNode* right) {
    ASTNode* node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_BINOP;
    node->op = copy_string(op);
    node->left = left;
    node->right = right;
    node->data_type = TYPE_INT; // 假设都是整数运算
    node->next = nullptr;
    return node;
}

ASTNode* create_unop_node(const char* op, ASTNode* operand) {
    ASTNode* node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_UNOP;
    node->op = copy_string(op);
    node->left = operand;
    node->data_type = operand ? operand->data_type : TYPE_INT;
    node->next = nullptr;
    return node;
}

ASTNode* create_int_node(int value) {
    ASTNode* node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_INT;
    node->data_type = TYPE_INT;
    node->int_value = value;
    node->next = nullptr;
    return node;
}

ASTNode* create_id_node(const char* name) {
    ASTNode* node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_ID;
    node->data_type = TYPE_INT;
    node->name = copy_string(name);
    node->next = nullptr;
    return node;
}

ASTNode* create_if_node(ASTNode* cond, ASTNode* if_body, ASTNode* else_body) {
    ASTNode* node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_IF;
    node->data_type = TYPE_VOID;
    node->cond = cond;
    node->left = if_body;
    node->right = else_body;
    node->next = nullptr;
    return node;
}

ASTNode* create_while_node(ASTNode* cond, ASTNode* body) {
    ASTNode* node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_WHILE;
    node->data_type = TYPE_VOID;
    node->cond = cond;
    node->left = body;
    node->next = nullptr;
    return node;
}

ASTNode* create_for_node(ASTNode* init, ASTNode* cond, ASTNode* step, ASTNode* body) {
    ASTNode* node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_FOR;
    node->data_type = TYPE_VOID;
    node->init = init;
    node->cond = cond;
    node->step = step;
    node->left = body;
    node->next = nullptr;
    return node;
}

ASTNode* create_input_node(const char* var) {
    ASTNode* node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_INPUT;
    node->data_type = TYPE_INT;
    node->name = copy_string(var);
    node->next = nullptr;
    return node;
}

ASTNode* create_output_node(ASTNode* expr) {
    ASTNode* node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_OUTPUT;
    node->data_type = TYPE_VOID;
    node->left = expr;
    node->next = nullptr;
    return node;
}

ASTNode* create_compound_node(ASTNode* stmt, ASTNode* next) {
    ASTNode* node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_COMPOUND;
    node->data_type = TYPE_VOID;
    node->left = stmt;
    node->next = next;
    return node;
}

// AST释放函数
void free_ast(ASTNode* node) {
    if (!node) return;

    free_ast(node->left);
    free_ast(node->right);
    free_ast(node->cond);
    free_ast(node->init);
    free_ast(node->step);
    free_ast(node->next);

    if (node->name) free((void*)node->name);
    if (node->op) free((void*)node->op);

    free(node);
}

// AST打印函数
void print_ast(ASTNode* node, int level) {
    if (!node) return;

    // 缩进
    for (int i = 0; i < level; i++) printf("  ");

    // 打印当前节点
    switch (node->type) {
        case NODE_PROGRAM: printf("PROGRAM\n"); break;
        case NODE_DECL: printf("DECL %s\n", node->name ? node->name : "(null)"); break;
        case NODE_ASSIGN: printf("ASSIGN %s\n", node->name ? node->name : "(null)"); break;
        case NODE_BINOP: printf("BINOP %s\n", node->op ? node->op : "(null)"); break;
        case NODE_UNOP: printf("UNOP %s\n", node->op ? node->op : "(null)"); break;
        case NODE_INT: printf("INT %d\n", node->int_value); break;
        case NODE_ID: printf("ID %s\n", node->name ? node->name : "(null)"); break;
        case NODE_IF: printf("IF\n"); break;
        case NODE_WHILE: printf("WHILE\n"); break;
        case NODE_FOR: printf("FOR\n"); break;
        case NODE_INPUT: printf("INPUT %s\n", node->name ? node->name : "(null)"); break;
        case NODE_OUTPUT: printf("OUTPUT\n"); break;
        case NODE_COMPOUND: printf("COMPOUND\n"); break;
    }

    // 递归打印子节点 - 根据节点类型决定打印哪些子节点
    switch (node->type) {
        case NODE_PROGRAM:
            print_ast(node->left, level + 1);   // declarations
            print_ast(node->right, level + 1);  // statements
            break;
        case NODE_COMPOUND:
            // 只打印left（当前语句），不打印next（避免重复）
            print_ast(node->left, level + 1);
            // 如果要打印链表，可以添加：
            // if (node->next) {
            //     for (int i = 0; i < level; i++) printf("  ");
            //     printf("NEXT ->\n");
            //     print_ast(node->next, level);
            // }
            break;
        case NODE_ASSIGN:
            print_ast(node->left, level + 1);   // 表达式
            break;
        case NODE_BINOP:
            print_ast(node->left, level + 1);   // 左操作数
            print_ast(node->right, level + 1);  // 右操作数
            break;
        case NODE_IF:
            print_ast(node->cond, level + 1);   // 条件
            print_ast(node->left, level + 1);   // if体
            print_ast(node->right, level + 1);  // else体
            break;
        case NODE_WHILE:
            print_ast(node->cond, level + 1);   // 条件
            print_ast(node->left, level + 1);   // 循环体
            break;
        case NODE_OUTPUT:
            print_ast(node->left, level + 1);   // 表达式
            break;
        // 添加其他节点类型的处理
    }
}
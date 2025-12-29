#include "ast.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

ASTNode* create_program_node(ASTNode* declarations, ASTNode* statements) {
    ASTNode* node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_PROGRAM;
    node->data_type = TYPE_VOID;
    node->left = declarations;
    node->right = statements;
    node->next = NULL;
    return node;
}

ASTNode* create_decl_node(const char* name, DataType type) {
    ASTNode* node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_DECL;
    node->data_type = type;
    node->name = copy_string(name);
    node->next = NULL;
    return node;
}

ASTNode* create_assign_node(const char* name, ASTNode* expr) {
    ASTNode* node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_ASSIGN;
    node->data_type = expr->data_type;
    node->name = copy_string(name);
    node->left = expr;
    node->next = NULL;
    return node;
}

ASTNode* create_binop_node(const char* op, ASTNode* left, ASTNode* right) {
    ASTNode* node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_BINOP;
    node->op = copy_string(op);
    node->left = left;
    node->right = right;
    node->next = NULL;
    // 简单的类型推断：假设两个操作数类型相同
    if (left && right) {
        node->data_type = left->data_type;
    } else if (left) {
        node->data_type = left->data_type;
    } else if (right) {
        node->data_type = right->data_type;
    } else {
        node->data_type = TYPE_INT;
    }
    return node;
}

ASTNode* create_unop_node(const char* op, ASTNode* operand) {
    ASTNode* node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_UNOP;
    node->op = copy_string(op);
    node->left = operand;
    node->data_type = operand->data_type;
    node->next = NULL;
    return node;
}

ASTNode* create_int_node(int value) {
    ASTNode* node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_INT;
    node->data_type = TYPE_INT;
    node->int_value = value;
    node->next = NULL;
    return node;
}

ASTNode* create_id_node(const char* name) {
    ASTNode* node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_ID;
    node->data_type = TYPE_INT;  // 假设都是int类型
    node->name = copy_string(name);
    node->next = NULL;
    return node;
}

ASTNode* create_if_node(ASTNode* cond, ASTNode* if_body, ASTNode* else_body) {
    ASTNode* node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_IF;
    node->data_type = TYPE_VOID;
    node->cond = cond;
    node->left = if_body;
    node->right = else_body;
    node->next = NULL;
    return node;
}

ASTNode* create_while_node(ASTNode* cond, ASTNode* body) {
    ASTNode* node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_WHILE;
    node->data_type = TYPE_VOID;
    node->cond = cond;
    node->left = body;
    node->next = NULL;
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
    node->next = NULL;
    return node;
}

ASTNode* create_input_node(const char* var) {
    ASTNode* node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_INPUT;
    node->data_type = TYPE_INT;
    node->name = copy_string(var);
    node->next = NULL;
    return node;
}

ASTNode* create_output_node(ASTNode* expr) {
    ASTNode* node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_OUTPUT;
    node->data_type = TYPE_VOID;
    node->left = expr;
    node->next = NULL;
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

// 辅助函数：复制字符串
const char* copy_string(const char* src) {
    if (!src) return nullptr;
    char* dst = (char*)malloc(strlen(src) + 1);
    strcpy(dst, src);
    return dst;
}
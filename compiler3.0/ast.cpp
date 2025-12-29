#include "ast.h"
#include <stdlib.h>
#include <string.h>

// 辅助函数：复制字符串
static char* copy_string(const char* src) {
    if (src == NULL) return NULL;
    char* dst = (char*)malloc(strlen(src) + 1);
    strcpy(dst, src);
    return dst;
}

ASTNode* create_program_node(ASTNode* declarations, ASTNode* statements) {
    ASTNode* node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_PROGRAM;
    node->left = declarations;
    node->right = statements;
    return node;
}

ASTNode* create_decl_node(const char* name, DataType type) {
    ASTNode* node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_DECL;
    node->name = copy_string(name);
    node->data_type = type;
    return node;
}

ASTNode* create_assign_node(const char* name, ASTNode* expr) {
    ASTNode* node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_ASSIGN;
    node->name = copy_string(name);
    node->left = expr;
    return node;
}

ASTNode* create_binop_node(const char* op, ASTNode* left, ASTNode* right) {
    ASTNode* node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_BINOP;
    node->op = copy_string(op);
    node->left = left;
    node->right = right;
    return node;
}

ASTNode* create_unop_node(const char* op, ASTNode* operand) {
    ASTNode* node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_UNOP;
    node->op = copy_string(op);
    node->left = operand;
    return node;
}

ASTNode* create_int_node(int value) {
    ASTNode* node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_INT;
    node->int_value = value;
    node->data_type = TYPE_INT;
    return node;
}

ASTNode* create_id_node(const char* name) {
    ASTNode* node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_ID;
    node->name = copy_string(name);
    node->data_type = TYPE_INT;
    return node;
}

ASTNode* create_if_node(ASTNode* cond, ASTNode* if_body, ASTNode* else_body) {
    ASTNode* node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_IF;
    node->cond = cond;
    node->left = if_body;
    node->right = else_body;
    return node;
}

ASTNode* create_while_node(ASTNode* cond, ASTNode* body) {
    ASTNode* node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_WHILE;
    node->cond = cond;
    node->left = body;
    return node;
}

ASTNode* create_for_node(ASTNode* init, ASTNode* cond, ASTNode* step, ASTNode* body) {
    ASTNode* node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_FOR;
    node->init = init;
    node->cond = cond;
    node->step = step;
    node->left = body;
    return node;
}

ASTNode* create_input_node(const char* var) {
    ASTNode* node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_INPUT;
    node->name = copy_string(var);
    return node;
}

ASTNode* create_output_node(ASTNode* expr) {
    ASTNode* node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_OUTPUT;
    node->left = expr;
    return node;
}

ASTNode* create_compound_node(ASTNode* stmt, ASTNode* next) {
    ASTNode* node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_COMPOUND;
    node->left = stmt;
    node->next = next;
    return node;
}

void free_ast(ASTNode* node) {
    // 待实现：递归释放AST节点
}

void print_ast(ASTNode* node, int level) {
    // 待实现：打印AST
}
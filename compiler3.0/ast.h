#ifndef AST_H
#define AST_H

#include "global.h"

// AST创建函数声明
ASTNode* create_program_node(ASTNode* declarations, ASTNode* statements);
ASTNode* create_decl_node(const char* name, DataType type);
ASTNode* create_assign_node(const char* name, ASTNode* expr);
ASTNode* create_binop_node(const char* op, ASTNode* left, ASTNode* right);
ASTNode* create_unop_node(const char* op, ASTNode* operand);
ASTNode* create_int_node(int value);
ASTNode* create_id_node(const char* name);
ASTNode* create_if_node(ASTNode* cond, ASTNode* if_body, ASTNode* else_body);
ASTNode* create_while_node(ASTNode* cond, ASTNode* body);
ASTNode* create_for_node(ASTNode* init, ASTNode* cond, ASTNode* step, ASTNode* body);
ASTNode* create_input_node(const char* var);
ASTNode* create_output_node(ASTNode* expr);
ASTNode* create_compound_node(ASTNode* stmt, ASTNode* next);

// AST工具函数
void free_ast(ASTNode* node);
void print_ast(ASTNode* node, int level);

#endif
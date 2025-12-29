#ifndef AST_H
#define AST_H

// 首先定义 DataType 枚举，其他文件需要它
typedef enum {
    TYPE_INT,
    TYPE_BOOL,
    TYPE_VOID
} DataType;

typedef enum {
    NODE_PROGRAM,
    NODE_DECL,
    NODE_ASSIGN,
    NODE_IF,
    NODE_WHILE,
    NODE_FOR,
    NODE_INPUT,
    NODE_OUTPUT,
    NODE_BINOP,
    NODE_UNOP,
    NODE_INT,
    NODE_ID,
    NODE_COMPOUND
} NodeType;

typedef struct ASTNode {
    NodeType type;
    DataType data_type;

    // 对于变量和整数
    const char* name;
    int int_value;

    // 对于操作符
    const char* op;

    // 子节点
    struct ASTNode* left;
    struct ASTNode* right;
    struct ASTNode* cond;  // 条件节点
    struct ASTNode* body;  // 循环体/if体
    struct ASTNode* else_body;  // else体
    struct ASTNode* init;  // for循环初始化
    struct ASTNode* step;  // for循环步进

    // 链表结构
    struct ASTNode* next;
} ASTNode;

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

// AST遍历和释放函数
void print_ast(ASTNode* node, int level);
void free_ast(ASTNode* node);

#endif
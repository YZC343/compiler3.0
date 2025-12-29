#ifndef QUADS_H
#define QUADS_H

#define MAX_QUADS 1000

typedef struct Quad {
    const char* op;
    const char* arg1;
    const char* arg2;
    const char* result;
    int block;  // 基本块编号
    int line;   // 源代码行号
} Quad;

typedef struct QuadList {
    Quad quads[MAX_QUADS];
    int count;
} QuadList;

// 四元式生成函数
void gen_quad(const char* op, const char* arg1, const char* arg2, const char* result);
void gen_quad_from_node(ASTNode* node);
void print_quads();
void optimize_quads();

// 临时变量管理
const char* new_temp();
void reset_temp();

#endif
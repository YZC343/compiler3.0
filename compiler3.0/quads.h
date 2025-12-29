#ifndef QUADS_H
#define QUADS_H

// 修改这行：包含 global.h 而不是 types.h
#include "global.h"

#define MAX_QUADS 1000

// 四元式结构定义
struct Quad {
    char* op;
    char* arg1;
    char* arg2;
    char* result;
    int block;
    int line;
};

// 四元式列表结构定义
struct QuadList {
    Quad quads[MAX_QUADS];
    int count;
};

// 函数声明
void gen_quad(const char* op, const char* arg1, const char* arg2, const char* result);
void print_quads(void);
void optimize_quads(void);
const char* new_temp(void);
void reset_temp(void);

#endif
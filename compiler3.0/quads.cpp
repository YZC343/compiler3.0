#include "quads.h"
#include <iostream>
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <cstdio>  // 添加这行以使用 sprintf

// 使用compiler.cpp中的全局四元式列表
extern QuadList quad_list;
extern int temp_counter;

void gen_quad(const char* op, const char* arg1, const char* arg2, const char* result) {
    if (quad_list.count >= MAX_QUADS) {
        std::cerr << "Error: Quad list full" << std::endl;
        return;
    }

    Quad* q = &quad_list.quads[quad_list.count];
    q->op = strdup(op ? op : "");
    q->arg1 = arg1 ? strdup(arg1) : strdup("");
    q->arg2 = arg2 ? strdup(arg2) : strdup("");
    q->result = result ? strdup(result) : strdup("");
    q->block = 0;
    q->line = 0;

    quad_list.count++;
}

void gen_quad_from_node(ASTNode* node) {
    // 简化实现，暂时不实现
    if (!node) return;
    // 可以根据节点类型生成不同的四元式
}

void print_quads() {
    std::cout << "No.\tOp\tArg1\tArg2\tResult" << std::endl;
    std::cout << "-----------------------------------------" << std::endl;

    for (int i = 0; i < quad_list.count; i++) {
        Quad* q = &quad_list.quads[i];
        std::cout << i << "\t"
                  << (q->op ? q->op : "") << "\t"
                  << (q->arg1 ? q->arg1 : "") << "\t"
                  << (q->arg2 ? q->arg2 : "") << "\t"
                  << (q->result ? q->result : "") << std::endl;
    }
}

const char* new_temp() {
    char* temp = (char*)malloc(10);
    sprintf(temp, "t%d", temp_counter++);
    return temp;
}

void reset_temp() {
    temp_counter = 0;
}

void optimize_quads() {
    // 简单的常量折叠优化
    for (int i = 0; i < quad_list.count; i++) {
        Quad* q = &quad_list.quads[i];

        // 检查是否是两个常量的运算
        if (q->arg1 && q->arg2 && isdigit(q->arg1[0]) && isdigit(q->arg2[0])) {
            int a = atoi(q->arg1);
            int b = atoi(q->arg2);
            int result = 0;

            if (strcmp(q->op, "+") == 0) result = a + b;
            else if (strcmp(q->op, "-") == 0) result = a - b;
            else if (strcmp(q->op, "*") == 0) result = a * b;
            else if (strcmp(q->op, "/") == 0 && b != 0) result = a / b;
            else if (strcmp(q->op, "%") == 0 && b != 0) result = a % b;

            // 替换为常量赋值
            if (q->op) free(q->op);
            if (q->arg1) free(q->arg1);
            if (q->arg2) free(q->arg2);

            q->op = strdup("=");
            q->arg1 = (char*)malloc(20);
            sprintf(q->arg1, "%d", result);
            q->arg2 = strdup("");
        }
    }
}
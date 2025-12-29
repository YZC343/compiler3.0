#include "quads.h"
#include <stdlib.h>
#include <string.h>

void gen_quad(const char* op, const char* arg1, const char* arg2, const char* result) {
    // 待实现
}

void print_quads() {
    // 待实现
}

const char* new_temp() {
    // 待实现
    static int temp_counter = 0;
    char* temp = (char*)malloc(10);
    sprintf(temp, "t%d", temp_counter++);
    return temp;
}

void reset_temp() {
    // 待实现
}

void optimize_quads() {
    // 待实现
}
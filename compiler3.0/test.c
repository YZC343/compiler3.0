/* 测试程序 - 包含所有要求的功能 */

int a;
int b;
int c;
int i;

// 声明和赋值
a = 10;
b = 20;

// 算术运算
c = a + b * 2;
c = (a + b) * 2;
c = a % 3;
c = a ^ 2;  // 幂运算

// 关系运算和逻辑运算
if (a > b && b < c) {
    output(a);
} else {
    output(b);
}

// while循环
i = 0;
while (i < 10) {
    c = c + i;
    i = i + 1;
}

// for循环
for (i = 0; i < 10; i = i + 1) {
    c = c * 2;
}

// 输入输出
input(a);
output(a + b);

// 复杂表达式
if (a == b || b != c && c > 0) {
    output(1);
}
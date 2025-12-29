%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 包含必要的头文件
#include "global.h"      // 定义 ASTNode, DataType 等
#include "ast.h"         // AST创建函数声明
#include "symbol.h"      // 符号表函数声明
#include "quads.h"       // 四元式函数声明
#include "compiler.tab.h" // Bison生成的头文件

// 声明外部变量
extern int yylineno;
extern char* yytext;
extern FILE* yyin;
extern int error_count;
extern int yylex(void);

// 全局 AST 根节点
ASTNode* program_node = NULL;

void yyerror(const char* s) {
    fprintf(stderr, "Syntax error at line %d: %s\n", yylineno, s);
    error_count++;
}
%}

// 定义 yylval 的联合类型
%union {
    int int_val;
    char* str_val;
    ASTNode* node;
}

// 定义 token
%token <int_val> INTEGER
%token <str_val> IDENTIFIER
%token INT IF ELSE WHILE FOR INPUT OUTPUT
%token ASSIGN EQ NEQ LT LE GT GE AND OR NOT
%token PLUS MINUS TIMES DIVIDE MOD POWER
%token LPAREN RPAREN LBRACE RBRACE SEMICOLON

// 定义非终结符的类型
%type <node> program declarations declaration statement_list statement
%type <node> expression bool_expr comparison_expr arithmetic_expr term factor
%type <node> if_stmt while_stmt for_stmt input_stmt output_stmt
%type <node> compound_stmt

// 运算符优先级
%right ASSIGN
%left OR
%left AND
%nonassoc EQ NEQ LT LE GT GE
%left PLUS MINUS
%left TIMES DIVIDE MOD
%right POWER
%right NOT UMINUS
%nonassoc LOWER_THAN_ELSE
%nonassoc ELSE

%expect 1  // 预期有1个移进/归约冲突

%%

// =========================================
// 程序结构
// =========================================
program
    : declarations statement_list
    {
        printf("DEBUG: Creating program node\n");
        printf("DEBUG: declarations = %p, statements = %p\n", $1, $2);
        program_node = create_program_node($1, $2);
        $$ = program_node;
        printf("Parsing completed successfully.\n");
    }
    ;

// =========================================
// 声明部分
// =========================================
declarations
    : declarations declaration
    {
        printf("DEBUG: Adding declaration to declarations list\n");
        $$ = create_compound_node($2, $1);
    }
    | /* empty */
    {
        printf("DEBUG: Empty declarations\n");
        $$ = NULL;
    }
    ;

declaration
    : INT IDENTIFIER SEMICOLON
    {
        printf("DEBUG: Creating declaration for %s\n", $2);
        $$ = create_decl_node($2, TYPE_INT);
        // 添加到符号表
        int sym_id = add_symbol($2, TYPE_INT);
        if (sym_id >= 0) {
            printf("DEBUG: Symbol %s added at index %d\n", $2, sym_id);
        } else {
            printf("DEBUG: Failed to add symbol %s\n", $2);
        }
    }
    ;

// =========================================
// 语句部分
// =========================================
statement_list
    : statement_list statement
    {
        printf("DEBUG: Adding statement to statement list\n");
        $$ = create_compound_node($2, $1);
    }
    | /* empty */
    {
        printf("DEBUG: Empty statement list\n");
        $$ = NULL;
    }
    ;

statement
    : compound_stmt
    {
        printf("DEBUG: Compound statement\n");
        $$ = $1;
    }
    | if_stmt
    {
        printf("DEBUG: If statement\n");
        $$ = $1;
    }
    | while_stmt
    {
        printf("DEBUG: While statement\n");
        $$ = $1;
    }
    | for_stmt
    {
        printf("DEBUG: For statement\n");
        $$ = $1;
    }
    | input_stmt
    {
        printf("DEBUG: Input statement\n");
        $$ = $1;
    }
    | output_stmt
    {
        printf("DEBUG: Output statement\n");
        $$ = $1;
    }
    | expression SEMICOLON
    {
        printf("DEBUG: Expression statement\n");
        $$ = $1;
    }
    | SEMICOLON
    {
        printf("DEBUG: Empty statement\n");
        $$ = NULL;
    }
    ;

compound_stmt
    : LBRACE statement_list RBRACE
    {
        printf("DEBUG: Compound block\n");
        $$ = $2;
    }
    ;

// =========================================
// 控制流语句
// =========================================
if_stmt
    : IF LPAREN bool_expr RPAREN statement %prec LOWER_THAN_ELSE
    {
        printf("DEBUG: Creating if statement (without else)\n");
        $$ = create_if_node($3, $5, NULL);
    }
    | IF LPAREN bool_expr RPAREN statement ELSE statement
    {
        printf("DEBUG: Creating if-else statement\n");
        $$ = create_if_node($3, $5, $7);
    }
    ;

while_stmt
    : WHILE LPAREN bool_expr RPAREN statement
    {
        printf("DEBUG: Creating while statement\n");
        $$ = create_while_node($3, $5);
    }
    ;

for_stmt
    : FOR LPAREN expression SEMICOLON bool_expr SEMICOLON expression RPAREN statement
    {
        printf("DEBUG: Creating for statement\n");
        $$ = create_for_node($3, $5, $7, $9);
    }
    ;

input_stmt
    : INPUT LPAREN IDENTIFIER RPAREN SEMICOLON
    {
        printf("DEBUG: Creating input statement for %s\n", $3);
        $$ = create_input_node($3);
        // 检查变量是否已声明
        if (lookup_symbol($3) < 0) {
            printf("WARNING: Variable %s not declared before input\n", $3);
        }
    }
    ;

output_stmt
    : OUTPUT LPAREN expression RPAREN SEMICOLON
    {
        printf("DEBUG: Creating output statement\n");
        $$ = create_output_node($3);
    }
    ;

// =========================================
// 表达式
// =========================================
expression
    : IDENTIFIER ASSIGN expression
    {
        printf("DEBUG: Creating assignment: %s = ...\n", $1);
        $$ = create_assign_node($1, $3);
        // 检查变量是否已声明
        int sym_id = lookup_symbol($1);
        if (sym_id < 0) {
            printf("WARNING: Variable %s not declared before assignment\n", $1);
        }
        // 生成四元式
        gen_quad("=", "expr_result", "", $1);
    }
    | bool_expr
    {
        $$ = $1;
    }
    ;

// =========================================
// 布尔表达式
// =========================================
bool_expr
    : bool_expr OR bool_expr
    {
        printf("DEBUG: Creating logical OR expression\n");
        $$ = create_binop_node("||", $1, $3);
    }
    | bool_expr AND bool_expr
    {
        printf("DEBUG: Creating logical AND expression\n");
        $$ = create_binop_node("&&", $1, $3);
    }
    | comparison_expr
    {
        $$ = $1;
    }
    | NOT bool_expr
    {
        printf("DEBUG: Creating logical NOT expression\n");
        $$ = create_unop_node("!", $2);
    }
    | LPAREN bool_expr RPAREN
    {
        $$ = $2;
    }
    ;

// =========================================
// 比较表达式
// =========================================
comparison_expr
    : arithmetic_expr EQ arithmetic_expr
    {
        printf("DEBUG: Creating == comparison\n");
        $$ = create_binop_node("==", $1, $3);
        gen_quad("==", $1->name ? $1->name : "t1",
                        $3->name ? $3->name : "t2",
                        new_temp());
    }
    | arithmetic_expr NEQ arithmetic_expr
    {
        printf("DEBUG: Creating != comparison\n");
        $$ = create_binop_node("!=", $1, $3);
        gen_quad("!=", $1->name ? $1->name : "t1",
                        $3->name ? $3->name : "t2",
                        new_temp());
    }
    | arithmetic_expr LT arithmetic_expr
    {
        printf("DEBUG: Creating < comparison\n");
        $$ = create_binop_node("<", $1, $3);
        gen_quad("<", $1->name ? $1->name : "t1",
                        $3->name ? $3->name : "t2",
                        new_temp());
    }
    | arithmetic_expr LE arithmetic_expr
    {
        printf("DEBUG: Creating <= comparison\n");
        $$ = create_binop_node("<=", $1, $3);
        gen_quad("<=", $1->name ? $1->name : "t1",
                        $3->name ? $3->name : "t2",
                        new_temp());
    }
    | arithmetic_expr GT arithmetic_expr
    {
        printf("DEBUG: Creating > comparison\n");
        $$ = create_binop_node(">", $1, $3);
        gen_quad(">", $1->name ? $1->name : "t1",
                        $3->name ? $3->name : "t2",
                        new_temp());
    }
    | arithmetic_expr GE arithmetic_expr
    {
        printf("DEBUG: Creating >= comparison\n");
        $$ = create_binop_node(">=", $1, $3);
        gen_quad(">=", $1->name ? $1->name : "t1",
                        $3->name ? $3->name : "t2",
                        new_temp());
    }
    | arithmetic_expr
    {
        $$ = $1;
    }
    ;

// =========================================
// 算术表达式
// =========================================
arithmetic_expr
    : arithmetic_expr PLUS term
    {
        printf("DEBUG: Creating addition: + \n");
        $$ = create_binop_node("+", $1, $3);
        // 生成四元式
        gen_quad("+", $1->name ? $1->name : "t1",
                        $3->name ? $3->name : "t2",
                        new_temp());
    }
    | arithmetic_expr MINUS term
    {
        printf("DEBUG: Creating subtraction: - \n");
        $$ = create_binop_node("-", $1, $3);
        gen_quad("-", $1->name ? $1->name : "t1",
                        $3->name ? $3->name : "t2",
                        new_temp());
    }
    | term
    {
        $$ = $1;
    }
    ;

term
    : term TIMES factor
    {
        printf("DEBUG: Creating multiplication: * \n");
        $$ = create_binop_node("*", $1, $3);
        gen_quad("*", $1->name ? $1->name : "t1",
                        $3->name ? $3->name : "t2",
                        new_temp());
    }
    | term DIVIDE factor
    {
        printf("DEBUG: Creating division: / \n");
        $$ = create_binop_node("/", $1, $3);
        gen_quad("/", $1->name ? $1->name : "t1",
                        $3->name ? $3->name : "t2",
                        new_temp());
    }
    | term MOD factor
    {
        printf("DEBUG: Creating modulo: %% \n");
        $$ = create_binop_node("%", $1, $3);
        gen_quad("%", $1->name ? $1->name : "t1",
                        $3->name ? $3->name : "t2",
                        new_temp());
    }
    | term POWER factor
    {
        printf("DEBUG: Creating power: ^ \n");
        $$ = create_binop_node("^", $1, $3);
        gen_quad("^", $1->name ? $1->name : "t1",
                        $3->name ? $3->name : "t2",
                        new_temp());
    }
    | factor
    {
        $$ = $1;
    }
    ;

// =========================================
// 因子（基本表达式）
// =========================================
factor
    : INTEGER
    {
        printf("DEBUG: Creating integer node: %d\n", $1);
        $$ = create_int_node($1);
    }
    | IDENTIFIER
    {
        printf("DEBUG: Creating identifier node: %s\n", $1);
        $$ = create_id_node($1);
        // 检查变量是否已声明
        int sym_id = lookup_symbol($1);
        if (sym_id < 0) {
            printf("WARNING: Variable %s not declared before use\n", $1);
        }
    }
    | MINUS factor %prec UMINUS
    {
        printf("DEBUG: Creating unary minus\n");
        $$ = create_unop_node("-", $2);
        gen_quad("uminus", $2->name ? $2->name : "temp", "", new_temp());
    }
    | LPAREN arithmetic_expr RPAREN
    {
        $$ = $2;
    }
    ;

%%

// =========================================
// 尾部C代码
// =========================================

// 空 - 所有功能已在头部定义
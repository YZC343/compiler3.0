%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 包含必要的头文件
#include "global.h"  // 定义 ASTNode, DataType 等
#include "ast.h"     // 声明 AST 创建函数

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

// 语法规则部分
program
    : declarations statement_list
    {
        program_node = create_program_node($1, $2);
        printf("Parsing completed successfully.\n");
    }
    ;

declarations
    : declarations declaration
    {
        $$ = create_compound_node($2, $1);
    }
    | /* empty */
    {
        $$ = NULL;
    }
    ;

declaration
    : INT IDENTIFIER SEMICOLON
    {
        $$ = create_decl_node($2, TYPE_INT);
    }
    ;

statement_list
    : statement_list statement
    {
        $$ = create_compound_node($2, $1);
    }
    | /* empty */
    {
        $$ = NULL;
    }
    ;

statement
    : compound_stmt
    | if_stmt
    | while_stmt
    | for_stmt
    | input_stmt
    | output_stmt
    | expression SEMICOLON
    | SEMICOLON
    ;

compound_stmt
    : LBRACE statement_list RBRACE
    {
        $$ = $2;
    }
    ;

if_stmt
    : IF LPAREN bool_expr RPAREN statement %prec LOWER_THAN_ELSE
    {
        $$ = create_if_node($3, $5, NULL);
    }
    | IF LPAREN bool_expr RPAREN statement ELSE statement
    {
        $$ = create_if_node($3, $5, $7);
    }
    ;

while_stmt
    : WHILE LPAREN bool_expr RPAREN statement
    {
        $$ = create_while_node($3, $5);
    }
    ;

for_stmt
    : FOR LPAREN expression SEMICOLON bool_expr SEMICOLON expression RPAREN statement
    {
        $$ = create_for_node($3, $5, $7, $9);
    }
    ;

input_stmt
    : INPUT LPAREN IDENTIFIER RPAREN SEMICOLON
    {
        $$ = create_input_node($3);
    }
    ;

output_stmt
    : OUTPUT LPAREN expression RPAREN SEMICOLON
    {
        $$ = create_output_node($3);
    }
    ;

expression
    : IDENTIFIER ASSIGN expression
    {
        $$ = create_assign_node($1, $3);
    }
    | bool_expr
    {
        $$ = $1;
    }
    ;

bool_expr
    : bool_expr OR bool_expr
    {
        $$ = create_binop_node("||", $1, $3);
    }
    | bool_expr AND bool_expr
    {
        $$ = create_binop_node("&&", $1, $3);
    }
    | comparison_expr
    {
        $$ = $1;
    }
    | NOT bool_expr
    {
        $$ = create_unop_node("!", $2);
    }
    | LPAREN bool_expr RPAREN
    {
        $$ = $2;
    }
    ;

comparison_expr
    : arithmetic_expr EQ arithmetic_expr
    {
        $$ = create_binop_node("==", $1, $3);
    }
    | arithmetic_expr NEQ arithmetic_expr
    {
        $$ = create_binop_node("!=", $1, $3);
    }
    | arithmetic_expr LT arithmetic_expr
    {
        $$ = create_binop_node("<", $1, $3);
    }
    | arithmetic_expr LE arithmetic_expr
    {
        $$ = create_binop_node("<=", $1, $3);
    }
    | arithmetic_expr GT arithmetic_expr
    {
        $$ = create_binop_node(">", $1, $3);
    }
    | arithmetic_expr GE arithmetic_expr
    {
        $$ = create_binop_node(">=", $1, $3);
    }
    | arithmetic_expr
    {
        $$ = $1;
    }
    ;

arithmetic_expr
    : arithmetic_expr PLUS term
    {
        $$ = create_binop_node("+", $1, $3);
    }
    | arithmetic_expr MINUS term
    {
        $$ = create_binop_node("-", $1, $3);
    }
    | term
    {
        $$ = $1;
    }
    ;

term
    : term TIMES factor
    {
        $$ = create_binop_node("*", $1, $3);
    }
    | term DIVIDE factor
    {
        $$ = create_binop_node("/", $1, $3);
    }
    | term MOD factor
    {
        $$ = create_binop_node("%", $1, $3);
    }
    | term POWER factor
    {
        $$ = create_binop_node("^", $1, $3);
    }
    | factor
    {
        $$ = $1;
    }
    ;

factor
    : INTEGER
    {
        $$ = create_int_node($1);
    }
    | IDENTIFIER
    {
        $$ = create_id_node($1);
    }
    | MINUS factor %prec UMINUS
    {
        $$ = create_unop_node("-", $2);
    }
    | LPAREN arithmetic_expr RPAREN
    {
        $$ = $2;
    }
    ;

%%

// 尾部C代码 - 可以为空
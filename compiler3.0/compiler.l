%{
#include "compiler.h"
#include "ast.h"
#include "symbol.h"
#include "quads.h"
#include "compiler.tab.h"  // 这行必须在最后

int line_num = 1;
int column_num = 1;

void update_position();
%}

%option noyywrap
%option yylineno

DIGIT    [0-9]
ID       [a-zA-Z_][a-zA-Z0-9_]*
%%

"/*"([^*]|(\*+[^*/]))*\*+"/"   { update_position(); }  /* 多行注释 */
"//".*                        { update_position(); }  /* 单行注释 */

"int"                         { update_position(); return INT; }
"if"                          { update_position(); return IF; }
"else"                        { update_position(); return ELSE; }
"while"                       { update_position(); return WHILE; }
"for"                         { update_position(); return FOR; }
"input"                       { update_position(); return INPUT; }
"output"                      { update_position(); return OUTPUT; }

"="                           { update_position(); return ASSIGN; }
"=="                          { update_position(); return EQ; }
"!="                          { update_position(); return NEQ; }
"<"                           { update_position(); return LT; }
"<="                          { update_position(); return LE; }
">"                           { update_position(); return GT; }
">="                          { update_position(); return GE; }
"&&"                          { update_position(); return AND; }
"||"                          { update_position(); return OR; }
"!"                           { update_position(); return NOT; }
"+"                           { update_position(); return PLUS; }
"-"                           { update_position(); return MINUS; }
"*"                           { update_position(); return TIMES; }
"/"                           { update_position(); return DIVIDE; }
"%"                           { update_position(); return MOD; }
"^"                           { update_position(); return POWER; }

"("                           { update_position(); return LPAREN; }
")"                           { update_position(); return RPAREN; }
"{"                           { update_position(); return LBRACE; }
"}"                           { update_position(); return RBRACE; }
";"                           { update_position(); return SEMICOLON; }

{DIGIT}+                      {
                                update_position();
                                yylval.int_val = atoi(yytext);
                                return INTEGER;
                              }

{ID}                          {
                                update_position();
                                yylval.str_val = strdup(yytext);
                                return IDENTIFIER;
                              }

[ \t]+                        { column_num += yyleng; }
\n                            { line_num++; column_num = 1; }

.                             {
                                printf("Error: Unexpected character '%c' at line %d, column %d\n",
                                       yytext[0], line_num, column_num);
                                column_num++;
                              }

%%

void update_position() {
    column_num += yyleng;
}
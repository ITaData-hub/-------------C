%{

/* Подключаем заголовки, определяем константы, функции */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define YYSTYPE char *
#define MAX_IDENT_LEN 256

char *strdup(const char *s);

%}

/* Токены */

%token T_WHILE T_IF T_ELSE T_FOR T_CONTINUE T_BREAK T_RETURN

%token T_IDENT T_NUMBER T_STRING

%token T_PLUS T_MINUS T_MULT T_DIV T_MOD T_AND T_OR T_NOT T_XOR

%token T_EQUAL T_NOT_EQUAL T_LESS_THAN T_GREATER_THAN T_LESS_EQUAL T_GREATER_EQUAL

%token T_INC T_DEC

%token T_LPAREN T_RPAREN T_LBRACE T_RBRACE T_LBRACKET T_RBRACKET T_COMMA T_SEMICOLON

%token T_COMMENT

%token T_WS

/* Правила */

%start program

%%

program:  /* Пустой код */
    | program statement
    ;

statement:
          /* Операторы управления */
          T_WHILE T_LPAREN expression T_RPAREN statement                   { printf("while(%s)\n", $3); }
        | T_IF T_LPAREN expression T_RPAREN statement                       { printf("if (%s)\n", $3); }
        | T_IF T_LPAREN expression T_RPAREN statement T_ELSE statement       { printf("if (%s)\n", $3); }
        | T_FOR T_LPAREN expression T_SEMICOLON expression T_SEMICOLON statement T_RPAREN { printf("for(%s; %s; %s)\n", $3, $5, $7); }
        | T_CONTINUE T_SEMICOLON        { printf("continue\n"); }
        | T_BREAK T_SEMICOLON           { printf("break\n"); }
        | T_RETURN expression T_SEMICOLON { printf("return %s\n", $2); }

          /* Операторы */
        | T_IDENT T_EQUAL expression T_SEMICOLON  { printf("%s = %s\n", $1, $3); }
        | T_IDENT T_INC T_SEMICOLON            { printf("%s++\n", $1); }
        | T_IDENT T_DEC T_SEMICOLON            { printf("%s--\n", $1); }

          /* Выражения */
        | expression T_SEMICOLON              { printf("expression %s\n", $1); }

          /* Комментарии */
        | T_COMMENT                 { /* Нечего делать */ }

          /* Пустой оператор */
        | T_SEMICOLON                { /* Тут тоже ничего нет */ }
        ;

expression:
          /* Математические операции */
          expression T_PLUS expression         { $$ = strdup($1); strcat($$, " + "); strcat($$, $3); }
        | expression T_MINUS expression        { $$ = strdup($1); strcat($$, " - "); strcat($$, $3); }
        | expression T_MULT expression         { $$ = strdup($1); strcat($$, " * "); strcat($$, $3); }
        | expression T_DIV expression          { $$ = strdup($1); strcat($$, " / "); strcat($$, $3); }
        | expression T_MOD expression          { $$ = strdup($1); strcat($$, " % "); strcat($$, $3); }
        | T_MINUS expression                   { $$ = strdup("-"); strcat($$, $2); }
        | T_LPAREN expression T_RPAREN         { $$ = strdup("("); strcat($$, $2); strcat($$, ")"); }
        | T_NUMBER                             { $$ = strdup($1); }
        | T_IDENT                              { $$ = strdup($1); }
        | T_STRING                             { $$ = strdup($1); }

          /* Логические операции */
        | expression T_AND expression          { $$ = strdup($1); strcat($$, " && "); strcat($$, $3); }
        | expression T_OR expression           { $$ = strdup($1); strcat($$, " || "); strcat($$, $3); }
        | T_NOT expression                     { $$ = strdup("!"); strcat($$, $2); }
        | expression T_EQUAL expression        { $$ = strdup($1); strcat($$, " == "); strcat($$, $3); }
        | expression T_NOT_EQUAL expression    { $$ = strdup($1); strcat($$, " != "); strcat($$, $3); }
        | expression T_LESS_THAN expression    { $$ = strdup($1); strcat($$, " < "); strcat($$, $3); }
        | expression T_GREATER_THAN expression { $$ = strdup($1); strcat($$, " > "); strcat($$, $3); }
        | expression T_LESS_EQUAL expression   { $$ = strdup($1); strcat($$, " <= "); strcat($$, $3); }
        | expression T_GREATER_EQUAL expression { $$ = strdup($1); strcat($$, " >= "); strcat($$, $3); }
        ;

%%

/* Функции */

char *strdup(const char *s)
{
    size_t size = strlen(s) + 1;
    char *p = (char *)malloc(size);
    if (p) memcpy(p, s, size);
    return p;
}

int main(int argc, char **argv)
{
    yyparse();
    return 0;
}

/* Обработка ошибок */

void yyerror(char const *s)
{
    fprintf(stderr, "%s\n", s);
}

int yywrap()
{
    return 1;
}

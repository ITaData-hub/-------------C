%{
#include "y.tab.h"
%}

%%
"int"           { return TYPE_INT; }
"char"          { return TYPE_CHAR; }
"float"         { return TYPE_FLOAT; }
"double"        { return TYPE_DOUBLE; }
"if"            { return IF; }
"else"          { return ELSE; }
"while"         { return WHILE; }
"do"            { return DO; }
"for"           { return FOR; }
"return"        { return RETURN; }
"continue"      { return CONTINUE; }
"break"         { return BREAK; }
"=="            { return EQ; }
"!="            { return NE; }
"<"             { return LT; }
">"             { return GT; }
"<="            { return LE; }
">="            { return GE; }
"+"             { return PLUS; }
"-"             { return MINUS; }
"*"             { return TIMES; }
"/"             { return DIVIDE; }
"%"             { return REM; }
"++"            { return INCREMENT; }
"--"            { return DECREMENT; }
"="             { return ASSIGN; }
"&&"            { return AND; }
"||"            { return OR; }
"!"             { return NOT; }
";"             { return SEMICOLON; }
"{"             { return LBRACE; }
"}"             { return RBRACE; }
"("             { return LPAREN; }
")"             { return RPAREN; }
"["             { return LBRACKET; }
"]"             { return RBRACKET; }
","             { return COMMA; }
"?"             { return QUESTIONMARK; }
":"             { return COLON; }
"\""            { return QUOTE; }
"'\''"          { return APOSTROPHE; }
[0-9]+          { yylval.intval = atoi(yytext); return INT_CONSTANT; }
[A-Za-z_][A-Za-z0-9_]*  { yylval.strval = strdup(yytext); return ID; }
[ \t] ;
\n          { ++yylineno; }
.           { printf("Unknown symbol: %s\n", yytext); }
%%

int yywrap() {
    return 1;
}

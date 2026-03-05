#ifndef TOKENS_H
#define TOKENS_H

typedef enum {
    T_INT = 256, T_CHAR, T_FLOAT, T_DOUBLE, // type specifiers
    T_CONTINUE, T_BREAK, T_RETURN, T_IF, T_ELSE, T_WHILE, T_DO, // control statements keywords
    T_ID, T_INT_CONSTANT, T_CHAR_CONSTANT, T_FLOAT_CONSTANT, T_DOUBLE_CONSTANT, // identifiers and constants
    T_PLUS, T_MINUS, T_MULT, T_DIV, T_MOD, // arithmetic operators
    T_EQUALS, T_NOT_EQUALS, T_LESS, T_LESS_EQUALS, T_GREATER, T_GREATER_EQUALS, // comparison operators
    T_ASSIGN, T_LOGICAL_AND, T_LOGICAL_OR, T_NOT, // assignment and logical operators
    T_LPAREN, T_RPAREN, T_LBRACE, T_RBRACE, T_LBRACKET, T_RBRACKET, // grouping symbols
    T_COMMA, T_PERIOD, T_DEREF, T_SEMICOLON // punctuation
} TokenType;

#endif //TOKENS_H
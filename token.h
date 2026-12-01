#include <stdio.h>

#ifndef TOKEN_H
#define TOKEN_H

extern const char* keywords[9];
extern const int keyword_count;
extern const char* operators[10];
extern const int operator_count;

typedef enum {
    STRING,
    IDENTIFIER,
    OPERATOR,
    KEYWORD,
    INTEGER
} TokenType;

typedef struct {
  char type[256];
  char lexeme[256];
  int start;
} Token;


// int add_token(Token tok);

// typedef struct {
//     Token *items;
//     size_t count;
//     size_t capacity;
// } TokenArray;

// int tokarr_push(TokenArray arr, Token tok);
// int tokarr_free(TokenArray arr);

void print_token(Token token);

#endif

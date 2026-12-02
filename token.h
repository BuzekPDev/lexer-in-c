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
  char type[16];
  char lexeme[256];
  int start;
} Token;

typedef struct {
    Token *items;
    size_t count;
    size_t capacity;
} TokenArray;

TokenArray token_array();
void tokarr_push(TokenArray *arr, Token tok);
void tokarr_free(TokenArray *arr);
void tokarr_size(TokenArray *arr);

void print_token(Token token);

#endif

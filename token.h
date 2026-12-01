#include <stdio.h>

extern const char* keywords[9];
extern const char* operators[10];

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

void print_token(Token token);

int is_keyword(char *lexeme);
int is_digit(char *lexeme);

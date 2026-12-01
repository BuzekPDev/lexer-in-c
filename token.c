#include <stdio.h>
#include "token.h"

const char* keywords[9] = {
    "if",
    "else",
    "const",
    "mut",
    "for",
    "while",
    "break",
    "skip",
    "return"
};

const int keyword_count = 9;

const char* operators[10] = {
    "+",
    "-",
    "*",
    "/",
    "=",
    ";",
    "(",
    ")",
    "{",
    "}"
};

const int operator_count = 10;

// print it as if it's json for readability
void print_token(Token token) {
  printf("{\n\ttype:\t\"%s\",\n\tstart:\t%d,\n\tlexeme:\t\"%s\"\n}\n",
         token.type, token.start, token.lexeme);
}

// int tokarr_push(TokenArray arr, Token tok) {

// }
// int tokarr_free(TokenArray arr);

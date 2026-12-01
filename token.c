#include <stdio.h>
#include "token.h"

const char* keywords[9] = {
    "if",
    "else",
    "for",
    "while",
    "break",
    "skip",
    "return"
};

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

void print_token(Token token) {
  printf("{\n\ttype:\t\"%s\",\n\tstart:\t%d,\n\tlexeme:\t\"%s\"\n}\n",
         token.type, token.start, token.lexeme);
}

// int is_keyword(char *lexeme) {
//     // for (int i = 0; i<)
// }

#include "token.h"

#ifndef LEXER_H
#define LEXER_H

int is_eof(char *c);
int is_quote(char *c);
int is_digit(char *c);
int is_whitespace(char *c);
int is_identifier(char *c);

Token match_string(char *input, int *cursor);
Token match_identifier(char *input, int *cursor);
Token match_integer(char *input, int *cursor);

int exit_on_null(Token *token, char *message);

Token match(char *input, int *cursor);

void lex(char *input);

#endif

#include "token.hpp"
#include "input.hpp"

#ifndef LEXER_H
#define LEXER_H

int is_eof(char c);
int is_quote(char c);
int is_digit(char c);
int is_whitespace(char c);
int is_identifier(char *c);

Token match_string(Input *input);
Token match_identifier(Input *input);
Token match_integer(Input *input);

// int exit_on_null(Token *token, char *message);

Token match(Input *input);

TokenArray lex(Input *input);

#endif

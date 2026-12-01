#include "token.h"

int is_eof(char *c);
int is_quote(char *c);
int is_digit(char *c);

Token *match_string();
Token *match_identifier();
Token *match_integer();

int exit_on_null(Token *token, char *message);

Token *match(char *input, int *cursor);

void lex(char *input);

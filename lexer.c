#include "lexer.h"
#include "token.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int is_eof(char *c) { return *c == '\0'; };
int is_quote(char *c) { return *c == '"'; };
int is_digit(char *c) { return isdigit(*c); };
int is_whitespace(char *c) {
  switch (*c) {
  case ' ':
  case '\n':
  case '\t':
    return 1;
  default:
    return 0;
  };
};

// TODO: implement a hash map
// bit packing into uint64 may suffice (enumerate the ints eg. Keyword.IF ==
// packed)
int is_keyword(char *c) {
  for (int i = 0; i < keyword_count; i++) {
    if (strcmp(c, keywords[i]) == 0) {
      return 1;
    }
  }

  return 0;
}

int is_operator(char *c) {
  for (int i = 0; i < operator_count; i++) {
    if (strcmp(operators[i], c) == 0) {
      return 1;
    }
  }

  return 0;
}

Token match_string(char *input, int *cursor) {
  char buffer[256] = {"\""};
  int len = 1;
  char c;

  int loop = 0;
  (*cursor)++;

  while (1) {
    loop++;

    if (loop > 100) {
      printf("Infinite loop in string matcher\n");
      printf("%s\n", buffer);
      exit(1);
    }

    c = input[*cursor];
    buffer[len++] = c;
    (*cursor)++;

    if (is_eof(&c)) {
      return (Token){
          .lexeme = "Unexpected EOF", .start = *cursor - len, .type = "ER"};
    }

    if (is_quote(&c)) {
      break;
    }
  }

  buffer[len] = '\0';

  Token tok = (Token){.type = "string", .start = *cursor - len};
  strcpy(tok.lexeme, buffer);

  return tok;
}

Token match_integer(char *input, int *cursor) {
  Token tok;

  return tok;
}

Token match_identifier(char *input, int *cursor) {
  int start = *cursor;
  char buffer[256];
  int len = 0;
  char c;

  int loop = 0;
  while (1) {
    loop++;

    if (loop > 10) {
      printf("Infinite loop in ident matcher");
      exit(1);
    }

    c = input[*cursor];

    if (is_whitespace(&c)) {
      break;
    }

    if (is_eof(&c)) {
      break;
    }

    if (is_operator(&c)) {
      break;
    }

    buffer[len++] = c;
    (*cursor)++;
  }

  buffer[len] = '\0';

  Token tok = {.start = start};

  if (is_keyword(buffer)) {
    strcpy(tok.type, buffer);
  } else {
    strcpy(tok.type, "identifier");
  }

  strcpy(tok.lexeme, buffer);

  return tok;
}

Token match(char *input, int *cursor) {
  char c[2];
  c[0] = input[*cursor];
  c[1] = '\0';

  if (is_quote(c)) {
    return match_string(input, cursor);
  }

  if (is_operator(c)) {
    Token tok = {.start = *cursor, .type = "operator", .lexeme = *c};
    (*cursor)++;
    return tok;
  }

  return match_identifier(input, cursor);

  // return (Token){.type = "ER", .lexeme = "ERRRRRR", .start = (*cursor)++};
}

void lex(char *input) {
  if (input == NULL) {
    printf("Invalid input");
    exit(1);
  }

  TokenArray tokens = token_array();

  int cursor = 0;

  // loop protection
  int loop = 0;
  while (cursor < strlen(input)) {
    loop++;

    if (loop > 100) {
      printf("Infinite loop\n");
      exit(1);
    }

    if (is_eof(&input[cursor])) {
      break;
    }

    if (is_whitespace(&input[cursor])) {
      cursor++;
      continue;
    }

    Token tok = match(input, &cursor);
    // tokens[count++] = tok;
    tokarr_push(&tokens, tok);
  }

  for (int i = 0; i < tokens.count; i++) {
    print_token(tokens.items[i]);
  }

  tokarr_free(&tokens);
}

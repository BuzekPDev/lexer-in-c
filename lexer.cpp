#include "lexer.hpp"
#include "input.hpp"
#include "token.hpp"
#include <cctype>
#include <cstdlib>
#include <cstring>

int is_eof(char c) { return c == '\0'; };
int is_quote(char c) { return c == '"'; };
int is_digit(char c) { return isdigit(c); };
int is_whitespace(char c) {
  switch (c) {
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

int is_operator(char c) {
  for (int i = 0; i < operator_count; i++) {
    if (c == *operators[i]) {
      return 1;
    }
  }

  return 0;
}

Token match_string(Input *input) {
  char buffer[256] = {"\""};
  int len = 1;
  char c;

  int loop = 0;
  input->cursor++;

  while (1) {
    loop++;

    if (loop > 100) {
      printf("Infinite loop in string matcher\n");
      exit(1);
    }

    c = input->data[input->cursor];
    buffer[len++] = c;
    input->cursor++;

    if (is_eof(c)) {
      return (Token){
          .type = "ER",
          .lexeme = "Unexpected EOF",
          .start = input->cursor - len
      };
    }

    if (is_quote(c)) {
      break;
    }
  }

  buffer[len] = '\0';

  Token tok = (Token){.type = "string", .start = input->cursor - len};
  strcpy(tok.lexeme, buffer);

  return tok;
}

Token match_integer(Input *input) {
  // unsigned int32 max length
  char buffer[11];
  int len = 0;

  while (1) {
    char c = input->data[input->cursor];

    if (is_eof(c)) {
      break;
    }

    if (is_whitespace(c)) {
      break;
    }

    if (is_operator(c)) {
      break;
    }

    buffer[len++] = c;
    input->cursor++;
  }

  buffer[len] = '\0';

  Token tok = {
      .type = "integer",
      .start = input->cursor - len,
  };

  strcpy(tok.lexeme, buffer);

  return tok;
}

Token match_identifier(Input *input) {
  int start = input->cursor;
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

    c = input->data[input->cursor];

    if (is_whitespace(c)) {
      break;
    }

    if (is_eof(c)) {
      break;
    }

    if (is_operator(c)) {
      break;
    }

    buffer[len++] = c;
    input->cursor++;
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

Token match(Input *input) {
  char c[2];
  c[0] = input->data[input->cursor];
  c[1] = '\0';

  if (is_quote(*c)) {
    return match_string(input);
  }

  if (is_digit(*c)) {
    return match_integer(input);
  }

  if (is_operator(*c)) {
    return {
        .type = "operator",
        .lexeme = { *c },
        .start = input->cursor++,
    };
  }

  return match_identifier(input);

  // return (Token){.type = "ER", .lexeme = "ERRRRRR", .start = (*cursor)++};
}

TokenArray lex(Input *input) {
  if (input == NULL) {
    printf("Invalid input");
    exit(1);
  }

  TokenArray tokens = token_array();

  // loop protection
  int loop = 0;
  while (input->cursor < input->size) {
    loop++;

    if (loop > 100) {
      printf("Infinite loop\n");
      exit(1);
    }

    if (is_eof(input->data[input->cursor])) {
      break;
    }

    // skip whitespace
    if (is_whitespace(input->data[input->cursor])) {
      input->cursor++;
      continue;
    }

    Token tok = match(input);
    tokarr_push(&tokens, tok);
  }

  // resize token array
  tokarr_size(&tokens);

  return tokens;
}

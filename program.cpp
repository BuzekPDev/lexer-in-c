#include <stddef.h>
#include <stdio.h>
// #include <stdlib.h>
#include "file.hpp"
#include "input.hpp"
#include "lexer.hpp"
#include "token.hpp"

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Usage: %s <filename>\n", argv[0]);
    return 1;
  }

  const char *file = argv[1];
  char *str = load_file(file);
  Input input = input_from_string(str);
  TokenArray tokens = lex(&input);

  for (int i = 0; i < tokens.count; i++) {
    print_token(tokens.items[i]);
  }

  return 0;
}

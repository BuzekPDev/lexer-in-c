#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const char *tokens[] = {"if", "else", "const", "mut", "=", ";", "+",
                        "-",  "/",    "*",     "(",   ")", "{", "}"};

const int tokens_count = sizeof(tokens) / sizeof(tokens[0]);
const int longest_token_size = 5;

struct Token {
  char type[256];
  char value[256];
  int start;
};

void print_token(struct Token token) {
  printf("{\n\ttype:\t\"%s\",\n\tstart:\t%d,\n\tvalue:\t\"%s\"\n}\n",
         token.type, token.start, token.value);
}

int is_reserved(char *buffer) {
  if (strlen(buffer) > longest_token_size) {
    return 0;
  }

  for (int i = 0; i < tokens_count; i++) {
    int res = strcmp(tokens[i], buffer);
    if (res == 0) {
      return 1;
    }
  }

  return 0;
}

char *get_ident_type(char *buffer) {
  if (is_reserved(buffer)) {
    return strdup(buffer);
  }

  return "identifier";
}

int is_whitespace(char character) {
  switch (character) {
  case ' ':
  case '\n':
  case '\t':
    return 1;
  default:
    return 0;
  };
}
// Return the allocated buffer directly instead of modifying a parameter
char *load_file(const char *filename) {
  FILE *fp = fopen(filename, "rb");
  if (fp == NULL) {
    perror("Failed to open file");
    return NULL;
  }

  // Find the size of the file
  fseek(fp, 0, SEEK_END);
  long length = ftell(fp);
  rewind(fp);

  // Allocate memory for the file contents + 1 byte for the null terminator
  // ('\0')
  char *buffer = malloc(length + 1);
  if (buffer == NULL) {
    fclose(fp);
    return NULL;
  }

  // Read the file into the buffer and null-terminate it
  size_t read_size = fread(buffer, 1, length, fp);
  buffer[read_size] = '\0';

  fclose(fp);
  return buffer;
}

int match_string(char *str, int *cursor, struct Token *token) {
  int loop = 0;
  int checkpoint = *cursor;

  char buffer[256];
  int len = 0;

  while (1) {
    loop++;

    if (loop > 20) {
      printf("Infinite loop during string matching");
      exit(1);
    }

    (*cursor)++;

    if (str[*cursor] == '"') {
      (*cursor)++;
      break;
    }

    if (str[*cursor] == '\0') {
      *cursor = checkpoint;
      return 1;
    }

    buffer[len++] = str[*cursor];
    printf("%d\n", *cursor);
  }

  buffer[len] = '\0';

  *token = (struct Token){.start = checkpoint, .type = "string"};
  strcpy(token->value, buffer);

  return 0;
}

int match_number() {}

void match_whitespace(char *str, int *cursor) {
  while (1) {
    if (!is_whitespace(str[*cursor])) {
      break;
    }
    (*cursor)++;
  }
}

int match_ident(char *str, int *cursor, struct Token *token) {
  int loop = 0;
  int checkpoint = *cursor;
  char buffer[256];
  int len = 0;

  while (1) {
    loop++;

    if (str[*cursor] == '\0') {
      printf("Unexpected EOF: %s\n", buffer);
      exit(1);
    }

    buffer[len++] = str[*cursor];
    buffer[len] = '\0';

    (*cursor)++;

    if (loop > 100) {
      printf("Infinite loop inside ident matcher\n");
      exit(1);
    }

    if (is_whitespace(str[*cursor]) || is_reserved(buffer)) {
      token->start = checkpoint;
      strcpy(token->type, get_ident_type(buffer));
      strcpy(token->value, buffer);
      return 0;
    }
  }

  *cursor = checkpoint;
  return 1;
}

int match(char *str, int *cursor, struct Token *token) {
  match_whitespace(str, cursor);
  printf("%c\n", str[*cursor]);

  if (str[*cursor] == '"') {
    return match_string(str, cursor, token);
  }

  return match_ident(str, cursor, token);
}

void lex(const char *filename) {
  char *contents = load_file(filename);
  if (contents == NULL) {
    return;
  }

  struct Token tokens[256];
  int count = 0;
  int cursor = 0;

  int loop = 0;

  while (cursor < strlen(contents) - 1) {
    loop++;
    struct Token tok;

    if (loop > 1000) {
      printf("Infinite loop\n");
      exit(1);
    }

    match(contents, &cursor, &tok);
    tokens[count++] = tok;
  }

  for (int i; i < count; i++) {
    print_token(tokens[i]);
  }

  free(contents);
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Usage: %s <filename>\n", argv[0]);
    return 1;
  }

  const char *file = argv[1];
  lex(file);

  return 0;
}

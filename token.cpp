#include <cstdlib>
#include <stdio.h>
#include <stdlib.h>
#include "token.hpp"
#include "panic.hpp"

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

TokenArray token_array() {
    return (TokenArray) {
        .items = NULL,
        .count = 0,
        .capacity = 0,
    };
}

void tokarr_push(TokenArray *arr, Token tok) {
    if (arr->count == arr->capacity) {
        // allocate cap*2
        int new_cap = arr->count == 0 ? 16 : arr->count*2;

        if (new_cap < arr->capacity) {
            panic("Integer overflow");
        }

        Token *tmp = (Token*) reallocarray(arr->items, new_cap, sizeof(tok));

        if (tmp == NULL) {
            panic("Realloc failed");
        }

        arr->items = tmp;
        arr->capacity = new_cap;
    }

    arr->items[arr->count++] = tok;
}

void tokarr_size(TokenArray *arr) {
    Token *tmp = (Token*) reallocarray(arr->items, arr->count, sizeof(arr->items[0]));

    if (tmp == NULL) {
        panic("Realloc failed");
    }

    arr->items = tmp;
    arr->capacity = arr->count;
}

void tokarr_free(TokenArray *arr) {
    free(arr->items);
    arr->items = NULL;
    arr->count = 0;
    arr->capacity = 0;
};

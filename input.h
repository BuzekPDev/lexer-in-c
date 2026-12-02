#ifndef INPUT_H
#define INPUT_H

typedef struct {
  int cursor;
  char *data;
  int size;
} Input;

Input input_from_string(char *str);

#endif

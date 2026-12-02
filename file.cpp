#include <stdio.h>
#include <stdlib.h>
#include "file.hpp"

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
  char *buffer = (char*) malloc(length + 1);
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

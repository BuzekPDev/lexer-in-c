#include <stdio.h>
#include <stdlib.h>
#include "panic.hpp"

void panic(const char *message) {
    printf("%s", message);
    exit(1);
}

#include <stdio.h>
#include <stdlib.h>
#include "panic.h"

void panic(char *message) {
    printf("%s", message);
    exit(1);
}

#include "input.h"
#include <string.h>

Input input_from_string(char *str) {
    return (Input) {
        .cursor = 0,
        .size = strlen(str),
        .data = str
    };
}

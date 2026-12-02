#include "input.hpp"
#include <string.h>

Input input_from_string(char *str) {
    return (Input) {
        .cursor = 0,
        .data = str,
        .size = (int) strlen(str),
    };
}

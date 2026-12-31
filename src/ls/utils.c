#include <string.h>

#include "utils.h"

bool is_same(const char* a, const char* b) { return strcmp(a, b) == 0; }

bool starts_with(const char character, const char* string) {
    return string[0] == character;
}

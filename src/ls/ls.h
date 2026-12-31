#include <dirent.h>
#include <stdbool.h>

struct Options {
    bool show_all_with_exceptions;
    bool show_all;
};

void show_listing(const char* path, const struct Options* options);

void display_entry(const struct dirent* entry, const struct Options* options);

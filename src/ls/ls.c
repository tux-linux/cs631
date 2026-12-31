#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "file_list.h"
#include "ls.h"
#include "utils.h"

struct Options options = {};

int main(int argc, char* argv[]) {
    int opt = 0;
    while ((opt = getopt(argc, argv, "AacdFfhiklnqRrSstuw")) != -1) {
        switch (opt) {
        case 'A':
            options.show_all_with_exceptions = true;
            break;
        case 'a':
            options.show_all = true;
            break;
        }
    }

    const char* path;
    if (optind >= argc)
        path = ".";
    else
        path = argv[argc - 1];
    show_listing(path, &options);

    return 0;
}

void show_listing(const char* path, const struct Options* options) {
    struct DirectoryList list = get_directory_list(path);

    for (const struct dirent *entry = list.entries,
                             *end = list.entries + list.entriesCount;
         entry < end; entry++) {
        display_entry(entry, options);
    }
}

void display_entry(const struct dirent* entry, const struct Options* options) {
    const char* name = entry->d_name;

    bool might_hide = starts_with('.', name);
    bool display = !starts_with('.', name) || options->show_all ||
                   (options->show_all_with_exceptions && !is_same(name, ".") &&
                    !is_same(name, ".."));

    if (display) {
        printf("%s\n", entry->d_name);
    }
}

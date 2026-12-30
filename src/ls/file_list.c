#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>

#include "file_list.h"

struct DirectoryList get_directory_list(const char* path) {
    struct DirectoryList d_list = {};
    DIR* d;
    d = opendir(path);
    if (d == NULL) {
        perror("opendir");
        return (struct DirectoryList){};
    }

    size_t count = 0;
    size_t capacity = 16; // Start capacity
    d_list.entries = malloc(capacity * sizeof(*d_list.entries));
    if (d_list.entries == NULL) {
        perror("malloc");
        closedir(d);
        return (struct DirectoryList){};
    }

    if (d) {
        struct dirent* entry;

        while ((entry = readdir(d)) != NULL) {
            // Growing the array's size if it's too small
            if (count == capacity) {
                capacity *= 2;
                struct dirent* tmp =
                    realloc(d_list.entries, capacity * sizeof(*d_list.entries));

                if (tmp == NULL) {
                    perror("realloc");
                    free(d_list.entries);
                    closedir(d);
                    return (struct DirectoryList){};
                }

                d_list.entries = tmp;
            }

            // Assigning new element to it
            d_list.entries[count] = *entry;
            count++;
        }

        closedir(d);
    }

    d_list.entriesCount = count;
    return d_list;
}

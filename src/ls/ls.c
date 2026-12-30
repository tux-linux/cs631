#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "file_list.h"
#include "ls.h"

struct Options options = {};

int main(int argc, char* argv[]) {
    int opt = 0;
    while ((opt = getopt(argc, argv, "AacdFfhiklnqRrSstuw")) != -1) {
        switch (opt) {
        case 'A':
            options.show_all_entries = true;
        case 'a':
            options.show_hidden_directories = true;
        }
    }

    return 0;
}

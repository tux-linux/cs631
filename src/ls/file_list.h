#include <dirent.h>
#include <limits.h>

#define MAX_NAME_BUF (NAME_MAX + 1)

struct DirectoryList {
    unsigned long long entriesCount;
    struct dirent* entries;
};

struct DirectoryList get_directory_list(const char* path);

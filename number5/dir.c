#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>

#define MAX_PATH 1024

void list_dirs(const char *path) {
    DIR *dir;
    struct dirent *entry;
    struct stat file_stat;
    char full_path[MAX_PATH];

    if ((dir = opendir(path)) == NULL) {
        perror("opendir");
        return;
    }

    printf("\n%s:\n", path);

    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_name[0] == '.') continue;

        printf("%s  ", entry->d_name);
    }
    printf("\n");

    rewinddir(dir);

    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }
        
        if (entry->d_name[0] == '.') continue;

        snprintf(full_path, sizeof(full_path), "%s/%s", path, entry->d_name);

        if (lstat(full_path, &file_stat) == -1) {
            perror("lstat");
            continue;
        }

        if (S_ISDIR(file_stat.st_mode)) {
            list_dirs(full_path);
        }
    }

    closedir(dir);
}

int main(int argc, char *argv[]) {
    const char *start_path;

    if (argc < 2) {
        start_path = ".";
    } else {
        start_path = argv[1];
    }

    list_dirs(start_path);

    return 0;
}

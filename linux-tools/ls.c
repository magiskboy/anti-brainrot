#include <dirent.h>
#include <stdio.h>
#include <string.h>

int main(int argc, char** argv) {
    if (argc > 3)  {
        perror("Usage: ls [path]");
        return 1;
    }

    char* path = argc == 1 ? "." : argv[1];
    DIR* dir = opendir(path);
    if (dir == NULL) {
        perror(path);
        return 1;
    }

    while (dir != NULL) {
        struct dirent* entry = readdir(dir);
        if (entry == NULL) {
            break;
        }

        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        if (entry->d_type == DT_DIR) {
            printf("\033[34m%s\033[0m\n", entry->d_name);
        }
        else {
            printf("\033[37m%s\033[0m\n", entry->d_name);
        }
    }
    closedir(dir);

    return 0;
}

#include <dirent.h>
#include <stdio.h>
#include <string.h>

void print_entry(struct dirent* entry, int depth, unsigned last_child) {
    printf("%*s", 2 * (depth - 1), "");
    if (last_child) {
        printf("└");
    }
    else {
        printf("├");
    }

    printf("── ");

    if (entry->d_type == DT_DIR) {
        printf("\033[34m%s\033[0m\n", entry->d_name);
    }
    else {
        printf("%s\n", entry->d_name);
    }
}

void tree(char* path, int depth) {
    DIR* dir = opendir(path);
    if (dir == NULL) {
        return;
    }

    struct dirent* entry;
    while (entry != NULL) {
        if (
            strcmp(entry->d_name, ".") != 0 &&
            strcmp(entry->d_name, "..") != 0
        ) {

          print_entry(entry, depth, 0);
          if (entry->d_type == DT_DIR) {
              char child[2048];
              sprintf(child, "%s/%s", path, entry->d_name);
              tree(child, depth + 1);
          }
        }

        //struct dirent* next = readdir(dir);
        entry = readdir(dir);
    }
    closedir(dir);
}

int main(int argc, char** argv) {
    if (argc > 3)  {
        perror("Usage: tree [path]");
        return 1;
    }

    char* path = argc == 1 ? "." : argv[1];
    tree(path, 1);
    return 0;
}

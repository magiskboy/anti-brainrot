#include <dirent.h>
#include <stdio.h>
#include <string.h>

void tree(char* path, int depth) {
    DIR* dir = opendir(path);
    if (dir == NULL) {
        return;
    }

    int indent = 2 * depth;
    while (dir != NULL) {
        struct dirent* entry = readdir(dir);
        if (entry == NULL) {
            break;
        }

        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        printf("%*s", depth * 2, "");
        if (entry->d_type == DT_DIR) {
            printf("\033[34m%s\033[0m\n", entry->d_name);
            char child[2048];
            sprintf(child, "%s/%s", path, entry->d_name);
            tree(child, depth + 1);
        }
        else {
            printf("\033[37m%s\033[0m\n", entry->d_name);
        }
        
    }
    closedir(dir);
}

int main(int argc, char** argv) {
    if (argc > 3)  {
        perror("Usage: tree [path]");
        return 1;
    }

    char* path = argc == 1 ? "." : argv[1];
    
    tree(path, 0);

    return 0;
}

#include <stdio.h>
#include <sys/stat.h>

int main(int argc, char** argv) {
    if (argc != 2) {
        perror("Usage: mkdir [path]");
        return 1;
    }

    char* path = argv[1];
    if (mkdir(path, 0777) != 0) {
        perror(path);
        return 1;
    }

    return 0;
}

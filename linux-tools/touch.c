#include <stdio.h>


int main(int argc, char** argv) {
    if (argc > 1) {
        for (int i = 1; i < argc; ++i) {
            char* path = argv[i];
            FILE* fp = fopen(path, "w");
            if (fp == NULL) {
                perror(path);
                return 1;
            }
            fclose(fp);
        }
        return 0;
    }

    printf("Usage: touch [file1]...\n");
    return 0;
}

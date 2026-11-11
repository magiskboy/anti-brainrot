#include <stdio.h>

void print_source(void* input) {
    char buffer[4096];
    while (fread(buffer, 1, sizeof buffer, input) > 0) {
        fputs(buffer, stdout);
    }
}

int main(int argc, char** argv) {
    if (argc == 1) {
        print_source(stdin);
        return 0;
    }

    for (unsigned i = 1; i < argc; ++i) {
        char* path = argv[i];
        FILE *fp = fopen(path, "r");
        if (fp == NULL) {
            perror(path);
        }
        
        else {
            char buffer[4096];
            print_source(fp);
        }

        fclose(fp);
    }

    return 0;
}

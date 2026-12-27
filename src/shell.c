#include "shell.h"

char *read_line(void) {
    size_t bufsize = READ_LINE_BUFSIZE;
    int position = 0;
    char *buffer = malloc(sizeof(char *) * bufsize);
    int c;

    if (!buffer) {
        fprintf(stderr, "kriminoSh: allocation error\n");
        exit(EXIT_FAILURE);
    }

    while (1) {
        c = getchar();

        if (c == EOF || c == '\n') {
            buffer[position] = '\0';
            return buffer;
        } else {
            if (position >= bufsize) {
                bufsize += READ_LINE_BUFSIZE;
                buffer = realloc(buffer, bufsize);
                if (!buffer) {
                    fprintf(stderr, "kriminoSh: allocation error\n");
                    exit(EXIT_FAILURE);
                }
            }
            buffer[position] = c;
            position++;
        }
    }
}

char **split_line(char *line) {}

int execute(char **args) {}

void shell_loop(void) {
    char *line;
    char **args;

    while (1) {
        printf("kriminoSh>");

        line = read_line();
        args = split_line(line);
        if (!execute(args)) {
            return;
        }
    }
}

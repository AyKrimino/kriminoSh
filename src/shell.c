#include "shell.h"
#include <stdlib.h>

char *read_line(void) {
    size_t bufsize = READ_LINE_BUFSIZE;
    int position = 0;
    char *buffer = malloc(sizeof(char) * bufsize);
    int c;

    if (!buffer) {
        goto error;
    }

    while (1) {
        c = getchar();

        if (c == EOF || c == '\n') {
            buffer[position] = '\0';
            return buffer;
        } else {
            if ((size_t)position >= bufsize - 1) {
                bufsize += READ_LINE_BUFSIZE;
                buffer = realloc(buffer, sizeof(char) * bufsize);
                if (!buffer) {
                    goto error;
                }
            }
            buffer[position] = c;
            position++;
        }
    }
error:
    free(buffer);
    fprintf(stderr, "kriminoSh: allocation error\n");
    exit(EXIT_FAILURE);
}

char **split_line(char *line) {
    size_t bufsize = TOKENS_BUFSIZE;
    int position = 0;
    char **tokens = malloc(sizeof(char *) * bufsize);

    if (!tokens) {
        goto error;
    }

    char *token = strtok(line, TOKENS_DELIM);
    while (token) {
        if ((size_t)position >= bufsize - 1) {
            bufsize += TOKENS_BUFSIZE;
            tokens = realloc(tokens, sizeof(char *) * bufsize);
            if (!tokens) {
                goto error;
            }
        }
        tokens[position] = token;
        position++;

        token = strtok(NULL, TOKENS_DELIM);
    }

    tokens[position] = NULL;
    return tokens;
error:
    free(tokens);
    fprintf(stderr, "kriminoSh: allocation error\n");
    exit(EXIT_FAILURE);
}

int execute(char **args) {
    if (args[0] == NULL) {
        return 1;
    }

    if (strcmp(args[0], "exit") == 0) {
        return 0;
    }

    fprintf(stdout, "You  typed: ");
    while (*args) {
        fprintf(stdout, "%s ", *args);
        args++;
    }
    fprintf(stdout, "\n");

    return 1;
}

void shell_loop(void) {
    char *line;
    char **args;
    int status = 1;

    while (status) {
        printf("kriminoSh> ");

        line = read_line();
        args = split_line(line);
        status = execute(args);
    }
}

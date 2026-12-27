#ifndef SHELL_H
#define SHELL_H

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define READ_LINE_BUFSIZE 1024
#define TOKENS_BUFSIZE 64
#define TOKENS_DELIM " \t\r\n\a"

void shell_loop(void);
char *read_line(void);
char **split_line(char *);
int execute(char **);

#endif

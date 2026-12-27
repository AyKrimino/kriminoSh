#ifndef SHELL_H
#define SHELL_H

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#define READ_LINE_BUFSIZE 1024

void shell_loop(void);
char *read_line(void);
char **split_line(char *);
int execute(char **);

#endif

#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <errno.h>

extern char **environ;

int execute_command(char **args, char *name, char *line,
		    unsigned long number, int interactive);
int wait_for_child(pid_t pid);

int execute_line(char *line, char *name, unsigned long number,
		 int interactive, int status);

char *resolve_command(const char *name, int *error);

int print_environment(void);

#endif

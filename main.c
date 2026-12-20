#include "shell.h"

/**
 * main - Entry point of the simple shell
 * @argc: Number of command line arguments
 * @argv: Command line arguments
 *
 * Return: Last command exit status
 */
int main(int argc, char **argv)
{
	char *line = NULL;
	size_t capacity = 0;
	int interactive, status = 0;
	unsigned long number = 0;

	(void)argc;
	interactive = isatty(STDIN_FILENO);

	while (1)
	{
		if (interactive)
			write(STDOUT_FILENO, "#cisfun$ ", 9);

		errno = 0;
		if (getline(&line, &capacity, stdin) == -1)
		{
			if (errno != 0)
			{
				perror(argv[0]);
				status = 1;
			}
			if (interactive)
				write(STDOUT_FILENO, "\n", 1);
			break;
		}

		number++;
		status = execute_line(line, argv[0], number,
				      interactive, status);
	}

	free(line);
	return (status);
}

#include "shell.h"

/**
 * is_separator - Checks whether a character is whitespace
 * @c: Character to check
 *
 * Return: 1 if whitespace, otherwise 0
 */
static int is_separator(char c)
{
	return (c == ' ' || c == '\t' || c == '\n' || c == '\r');
}

/**
 * count_words - Counts arguments in an input line
 * @line: Input line
 *
 * Return: Number of arguments
 */
static size_t count_words(char *line)
{
	size_t count = 0;

	while (*line != '\0')
	{
		while (is_separator(*line))
			line++;

		if (*line == '\0')
			break;

		count++;

		while (*line != '\0' && !is_separator(*line))
			line++;
	}

	return (count);
}

/**
 * split_command - Splits an input line into arguments
 * @line: Input line
 *
 * Return: Argument array or NULL on failure
 */
static char **split_command(char *line)
{
	char **args;
	size_t count, i = 0;

	count = count_words(line);

	args = malloc(sizeof(char *) * (count + 1));
	if (args == NULL)
		return (NULL);

	while (*line != '\0')
	{
		while (is_separator(*line))
		{
			*line = '\0';
			line++;
		}

		if (*line == '\0')
			break;

		args[i++] = line;

		while (*line != '\0' && !is_separator(*line))
			line++;
	}

	args[i] = NULL;

	return (args);
}

/**
 * execute_line - Parses and executes an input line
 * @line: Input line
 * @name: Shell program name
 * @number: Input line number
 * @interactive: Interactive mode indicator
 * @status: Previous command exit status
 *
 * Return: Current command exit status
 */
int execute_line(char *line, char *name, unsigned long number,
		 int interactive, int status)
{
	char **args;

	args = split_command(line);
	if (args == NULL)
	{
		perror(name);
		return (1);
	}

	if (args[0] != NULL &&
	    args[0][0] == 'e' && args[0][1] == 'x' &&
	    args[0][2] == 'i' && args[0][3] == 't' &&
	    args[0][4] == '\0')
	{
		free(args);
		free(line);
		exit(status);
	}

	if (args[0] != NULL &&
	    args[0][0] == 'e' && args[0][1] == 'n' &&
	    args[0][2] == 'v' && args[0][3] == '\0')
		status = print_environment();
	else if (args[0] != NULL)
		status = execute_command(args, name, line,
					 number, interactive);

	free(args);

	return (status);
}

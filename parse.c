#include "shell.h"

/**
 * split_command - Splits an input line into arguments
 * @line: Input line
 *
 * Return: Argument array or NULL on failure
 */
static char **split_command(char *line)
{
	char **args, *cursor, *token;
	size_t count = 0, i = 0;

	cursor = line;

	while (*cursor != '\0')
	{
		cursor += strspn(cursor, " \t\r\n");
		if (*cursor == '\0')
			break;

		count++;
		cursor += strcspn(cursor, " \t\r\n");
	}

	args = malloc(sizeof(char *) * (count + 1));
	if (args == NULL)
		return (NULL);

	token = strtok(line, " \t\r\n");

	while (token != NULL)
	{
		args[i++] = token;
		token = strtok(NULL, " \t\r\n");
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

	if (args[0] != NULL)
		status = execute_command(args, name, line,
					 number, interactive);

	free(args);

	return (status);
}

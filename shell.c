#include "shell.h"

/**
 * report_error - Displays an execution error
 * @name: Shell program name
 * @command: Command that failed
 * @number: Current input line number
 * @interactive: Interactive mode indicator
 * @error: Execution error number
 *
 * Return: Nothing
 */
static void report_error(char *name, char *command,
			 unsigned long number, int interactive, int error)
{
	if (interactive)
	{
		errno = error;
		perror(name);
	}
	else if (error == ENOENT || error == ENOTDIR)
		fprintf(stderr, "%s: %lu: %s: not found\n",
			name, number, command);
	else
		fprintf(stderr, "%s: %lu: %s: %s\n",
			name, number, command, strerror(error));
}

/**
 * wait_for_child - Waits for a child process
 * @pid: Child process identifier
 *
 * Return: Child exit status
 */
int wait_for_child(pid_t pid)
{
	int status;
	pid_t result;

	do {
		result = waitpid(pid, &status, 0);
	} while (result == -1 && errno == EINTR);

	if (result == -1)
	{
		perror("waitpid");
		return (1);
	}

	if (WIFEXITED(status))
		return (WEXITSTATUS(status));

	if (WIFSIGNALED(status))
		return (128 + WTERMSIG(status));

	return (1);
}

/**
 * execute_command - Executes a single command
 * @args: NULL-terminated command argument array
 * @name: Name of the shell
 * @line: Dynamically allocated input line
 * @number: Current input line number
 * @interactive: Interactive mode indicator
 *
 * Return: Command exit status
 */
int execute_command(char **args, char *name, char *line,
		    unsigned long number, int interactive)
{
	pid_t pid;
	int error;
	char *path;

	path = resolve_command(args[0], &error);
	if (path == NULL)
	{
		report_error(name, args[0], number, interactive, error);
		return (error == ENOENT || error == ENOTDIR ? 127 : 126);
	}

	pid = fork();
	if (pid == -1)
	{
		perror(name);
		free(path);
		return (1);
	}

	if (pid == 0)
	{
		execve(path, args, environ);
		error = errno;
		report_error(name, args[0], number, interactive, error);
		free(path);
		free(args);
		free(line);

		if (error == ENOENT || error == ENOTDIR)
			_exit(127);

		_exit(126);
	}

	free(path);
	return (wait_for_child(pid));
}

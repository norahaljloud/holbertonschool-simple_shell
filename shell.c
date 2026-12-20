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
 * @command: Command to execute
 * @name: Name of the shell
 * @line: Dynamically allocated input line
 * @number: Current input line number
 * @interactive: Interactive mode indicator
 *
 * Return: Command exit status
 */
int execute_command(char *command, char *name, char *line,
		    unsigned long number, int interactive)
{
	pid_t pid;
	char *args[2];
	int error;

	args[0] = command;
	args[1] = NULL;

	pid = fork();
	if (pid == -1)
	{
		perror(name);
		return (1);
	}

	if (pid == 0)
	{
		execve(command, args, environ);
		error = errno;
		report_error(name, command, number, interactive, error);
		free(line);

		if (error == ENOENT || error == ENOTDIR)
			_exit(127);

		_exit(126);
	}

	return (wait_for_child(pid));
}

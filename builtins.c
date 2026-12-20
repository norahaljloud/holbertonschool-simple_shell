#include "shell.h"

/**
 * write_all - Writes all bytes to standard output
 * @text: Text to write
 * @length: Number of bytes
 *
 * Return: 0 on success, 1 on failure
 */
static int write_all(const char *text, size_t length)
{
	ssize_t written;

	while (length > 0)
	{
		written = write(STDOUT_FILENO, text, length);

		if (written == -1 && errno == EINTR)
			continue;

		if (written <= 0)
			return (1);

		text += written;
		length -= written;
	}

	return (0);
}

/**
 * print_environment - Prints the current environment
 *
 * Return: 0 on success, 1 on failure
 */
int print_environment(void)
{
	size_t i, length;

	for (i = 0; environ[i] != NULL; i++)
	{
		length = 0;

		while (environ[i][length] != '\0')
			length++;

		if (write_all(environ[i], length) != 0)
			return (1);

		if (write_all("\n", 1) != 0)
			return (1);
	}

	return (0);
}

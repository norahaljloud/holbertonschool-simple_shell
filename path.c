#include "shell.h"

/**
 * get_path - Finds PATH in the environment
 *
 * Return: PATH value or NULL
 */
static char *get_path(void)
{
	size_t i;
	char *entry;

	for (i = 0; environ[i] != NULL; i++)
	{
		entry = environ[i];

		if (entry[0] == 'P' && entry[1] == 'A' &&
		    entry[2] == 'T' && entry[3] == 'H' &&
		    entry[4] == '=')
			return (entry + 5);
	}

	return (NULL);
}

/**
 * make_candidate - Builds an executable pathname
 * @dir: Directory name
 * @length: Directory length
 * @name: Command name
 *
 * Return: Allocated pathname or NULL
 */
static char *make_candidate(const char *dir, size_t length,
			    const char *name)
{
	char *result;
	size_t i, j = 0, size = 0;

	while (name[size] != '\0')
		size++;

	result = malloc(length + size + 2);
	if (result == NULL)
		return (NULL);

	for (i = 0; i < length; i++)
		result[j++] = dir[i];

	if (length != 0)
		result[j++] = '/';

	for (i = 0; i < size; i++)
		result[j++] = name[i];

	result[j] = '\0';

	return (result);
}

/**
 * can_execute - Checks whether a file can be executed
 * @path: Executable pathname
 * @error: Error output
 *
 * Return: 1 if executable, otherwise 0
 */
static int can_execute(char *path, int *error)
{
	struct stat info;

	if (stat(path, &info) == -1)
	{
		if (errno != ENOENT && errno != ENOTDIR)
			*error = errno;
		return (0);
	}

	if (!S_ISREG(info.st_mode) || access(path, X_OK) == -1)
	{
		*error = EACCES;
		return (0);
	}

	return (1);
}

/**
 * search_path - Searches PATH directories
 * @name: Command name
 * @error: Error output
 *
 * Return: Executable pathname or NULL
 */
static char *search_path(const char *name, int *error)
{
	char *path = get_path(), *end, *candidate;

	if (path == NULL)
		return (NULL);

	while (1)
	{
		end = path;

		while (*end != '\0' && *end != ':')
			end++;

		candidate = make_candidate(path, end - path, name);
		if (candidate == NULL)
		{
			*error = ENOMEM;
			return (NULL);
		}

		if (can_execute(candidate, error))
			return (candidate);

		free(candidate);

		if (*end == '\0')
			break;

		path = end + 1;
	}

	return (NULL);
}

/**
 * resolve_command - Resolves a command to an executable file
 * @name: Command name
 * @error: Error output
 *
 * Return: Allocated executable pathname or NULL
 */
char *resolve_command(const char *name, int *error)
{
	const char *cursor = name;
	char *candidate;

	*error = ENOENT;

	while (*cursor != '\0' && *cursor != '/')
		cursor++;

	if (*cursor == '\0')
		return (search_path(name, error));

	candidate = make_candidate("", 0, name);
	if (candidate == NULL)
	{
		*error = ENOMEM;
		return (NULL);
	}

	if (can_execute(candidate, error))
		return (candidate);

	free(candidate);

	return (NULL);
}

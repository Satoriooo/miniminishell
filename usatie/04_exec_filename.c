#include <unistd.h>
#include <sys/wait.h>

#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <bsd/string.h>

#include <stdio.h>
#include <readline/readline.h>
#include <readline/history.h>


void	line_execute(char *line);
char	*search_path(char *filename);
void	fatal_error(char *msg);


// read a line from stdin and add to history
int main(void)
{
	char *line;

	rl_outstream = stderr;
	while (1)
	{
		line = readline("minishell$ ");
		if (line == NULL)
			break;
		if (*line)
			add_history(line);
		
		line_execute(line);
		// HERE: interpret line as a command
		free(line);
	}
	exit(0);
}

void fatal_error(char *msg)
{
	dprintf(STDERR_FILENO, "Fatal error: %s\n", msg);
	exit(1);
}

void line_execute(char *line)
{
	pid_t		pid;
	int			status;
	char		*av[] = {line, NULL};
	extern char	**environ;
	char 		*path;

	pid = fork();
	if (pid < 0)
		perror("failed to fork().");

	// This time line is just a command name, not full path
	path = search_path(line);
	if (path == NULL)
	{
		fprintf(stderr, "%s: command not found\n", line);
		return ;
	}
	if (pid == 0) // child
	{
		execve(path, av, environ);
		// The line below won't be executed if exec successs
		perror("failed to execev.");
		exit(1);
	}
	else
	{
		waitpid(pid, &status, 0);
	}
}

#define MAX_PATH 2048

char *search_path(char *filename)
{
	char	path[MAX_PATH];
	char	*data;
	char	*str;
	char	*end;

	// find a line which start with "PATH="
	data = getenv("PATH");
	if (data == NULL)
	return (NULL);
	
	while (*data)
	{
		bzero(path, MAX_PATH);
		// Split the line by ":"
		end = strchr(data, ':');
		if (end)
			str = strncpy(path, data, end - data);
		else
			str = strncpy(path, data, MAX_PATH);
		strlcat(str, "/", MAX_PATH);
		strlcat(str, filename, MAX_PATH);
		if (access(str, X_OK) == 0)
		{
			char *dup;
			dup = strdup(str);
			if (dup == NULL)
				fatal_error("strdup");
			return (dup);
		}
		if (end == NULL)
			return (NULL);
		data = end + 1;
	}
	return (NULL);
}

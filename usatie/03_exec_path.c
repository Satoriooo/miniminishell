#include <unistd.h>
#include <sys/wait.h>

#include <unistd.h>
#include <stdlib.h>

#include <stdio.h>
#include <readline/readline.h>
#include <readline/history.h>

void line_execute(char *line);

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

void line_execute(char *line)
{
	extern char	**environ;
	pid_t		pid;
	int			status;
	char		*av[] = {line, NULL};

	pid = fork();
	if (pid < 0)
		perror("failed to fork().");
	if (pid == 0) // child
	{
		execve(line, av, environ);
		// The line below won't be executed if exec successs
		perror("failed to execev.");
		exit(1);
	}
	else
	{
		waitpid(pid, &status, 0);
	}
}

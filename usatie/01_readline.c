#include <unistd.h>
#include <stdlib.h>

#include <stdio.h>
#include <readline/readline.h>
#include <readline/history.h>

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
		// HERE: interpret line as a command
		free(line);
	}
	exit(0);
}

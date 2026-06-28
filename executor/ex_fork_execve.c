#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>
#include <bsd/string.h>

int main (int ac, char **av) // need fullpath for command ("/bin/ls, usr/bin/wc ...")
{
	extern char **environ;
	pid_t pid;

	if (ac < 2)
	{
		fprintf(stderr, "Invalid input\n");
		exit(1);
	}
	pid = fork();
	if (pid < 0)
	{
		fprintf(stderr, "fork failed.\n");
		exit(1);
	}
	if (pid == 0) // child process
	{
		// Now I need to pass the full path of commands
		// Later the programm should check if the command exists
		// Check environ "PATH=..."
		execve(av[1], &av[1], environ);
		int j = 0;
		while(environ)
			printf("env: %s\n", *environ++);
		perror("execve failed.");
		exit(99);
	}
	else // parent
	{
		int status;

		waitpid(pid, &status, 0);
		printf("child (pid=%d) finished.\n", pid);
		if (WIFEXITED(status))
			printf("exit, status=%d\n", WEXITSTATUS(status));
		else if (WIFSIGNALED(status))
			printf("signal, sig=%d\n", WTERMSIG(status));
		else
			printf("abnormal exit\n");
		exit(0);
	}
}


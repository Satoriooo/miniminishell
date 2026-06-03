#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>

// pid_fork(void);
// int execve(const char *path,
//		char * const argv[],
//		char * const envp[]);
// pid_t waitpid(pid_t pid, 
//		int *status.
//		int options);

// Usage: execl("bin/cat", "cat", "hello.txt", NULL);
// 			output: Hello world!

int main (int ac, char **av)
{
	extern char **environ;
	pid_t pid;

	// if (ac != 3)
	// {
	// 	fprintf(stderr, "Invalid input\n");
	// 	exit(1);
	// }
	pid = fork();
	if (pid < 0)
	{
		fprintf(stderr, "fork failed.\n");
		exit(1);
	}
	if (pid == 0) // Child process
	{
		char *lsArg[] = {"ls", "-l", NULL};
		execve("/bin/ls", lsArg, environ);
		perror("execve failed.");
		exit(99);
	}
	else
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

#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
int main(void){
	printf("PID before fork: %d\n", getpid());
	pid_t pid = fork();
	if (pid == -1){
		perror("fork");
		return 1;
	}
	else if(pid == 0){
		printf("I'm child & here is my PID: %d, this is my parent PID: %d\n", getpid(), getppid());
	}
	else{
		printf("I'm parent & here is my PID: %d, here is child PID: %d\n", getpid(), pid);
		wait(NULL);
		printf("My Child has been died, I'm going as well\n");
}
	return 0;
}

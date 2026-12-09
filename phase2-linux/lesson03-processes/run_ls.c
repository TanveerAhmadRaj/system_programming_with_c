#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>


int main(void){
	pid_t pid = fork();
	if (pid == -1){
		perror("fork");
		return 1;		
}
	if(pid == 0){
		char * args[] = {"gayab_program", NULL};
		execvp("gayab_program", args);

		perror("execvp");
		return 1;
}
	wait(NULL);
	printf("ls finishes its taks, Now, I'm going  aswell\n");
	return 0;
}

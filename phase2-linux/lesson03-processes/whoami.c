#include <stdio.h>
#include <unistd.h>


int main(void){
	printf("My PID:\t\t%d\n", getpid());
	printf("My parent PID\t\t%d\n",  getppid());
	return 0;
}

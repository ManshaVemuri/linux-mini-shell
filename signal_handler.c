#include"main.h"
extern char prompt[20];
extern int pid;
void signal_handler( int signum )
{
	if ( signum == SIGINT )
	{
		//Child is present or not
		printf("The pid is => %d\n", pid);
		if( pid == 0)  //child is not present
		{
	        	printf("\n");
	        	printf("%s ", prompt);
	        	fflush(stdout);
		}
	}
	else if ( signum == SIGTSTP)
	{
		//check if chile is present or not
		if( pid == 0)
		{
		   printf("\n");
		   printf("%s ", prompt);
		   fflush(stdout);
		}
		else
		{
			// to store the stopped process info into the linked list
			job_t *new = malloc(sizeof(job_t));
                        new->pid = pid;
                        strcpy(new->command, current_cmd);   // copied ONCE
                        new->status = JOB_STOPPED;
                        new->next = job_head;
                        job_head = new;

			printf("\n[%d] Stopped %s\n", pid, current_cmd);
                      

		}
	}
	else if ( signum == SIGCHLD )
	{
		// use waitpid to clear the resources
		while (waitpid(-1, NULL, WNOHANG) > 0);
	}
}


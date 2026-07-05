
#include"main.h"
char *external_commands[200];
char  *argv[30];
int pid = 0;
int status;
job_t *job_head = NULL;
char current_cmd[30];
void scan_input(char *prompt, char *input_string )
{
	signal(SIGINT, signal_handler);
	signal(SIGTSTP, signal_handler);

        extract_external_commands(external_commands);
        while(1)
        {
          printf("%s ", prompt);
          scanf(" %[^\n]", input_string);
          // getchar();
          // validate the input string is ps1
          if((strncmp(input_string, "PS1=", 4)) == 0 )
          {
                  char *new_prompt = input_string + 4;

                  //check if space is present or not
                  if (strchr(new_prompt, ' ') != NULL)
                  continue;  // do nothing
                  else
                  strcpy(prompt, new_prompt);  //change prompt
          }
          else
          {
                  //to get first word of our input_string
                  //to compare and check what type of command it is
                  char *cmd = get_command(input_string);
                  //printf("The first word is %s\n", cmd);

		  int res = check_command_type(cmd);
		 // printf("The command is %d\n", res); // to check what command is returned by return value
                  
                  //check the command type is BUILTIN or not
		  if(res == BUILTIN)
	          {
	                execute_internal_commands(input_string);
		  }
		  //check the command type is EXTERNAL or not
                  else if( res == EXTERNAL )
                  {
	              int pipe_flag = 0;
		     // char *argv[30];
                      // 1] convert 1D array i.e input_string to 2D array argv
                      int len = strlen(input_string);

                      char *temp = input_string;

                      char *token;
		      int i=0;

                      token = strtok(temp, " ");
                     // printf("The %s\n",token);

                      while( token)
                      {
                          argv[i++] = token;
                          token = strtok(NULL," ");
                      }
                      argv[i]=NULL;

		      //2] validate pipe is present or not
		      for(int i=0; argv[i] != NULL; i++ )
		      {
			      if( strcmp(argv[i], "|") == 0 )
			      {
				      pipe_flag = 1;
				      break;
			      }
		      } 

		      strcpy(current_cmd, input_string); // Save the current command so SIGTSTP handler can store it when the process is stopped

		      //Create a child process
	               pid = fork();
		      if ( pid == 0 )
		      {
			      //child
			      signal(SIGINT, SIG_DFL);
			      signal(SIGTSTP, SIG_DFL);
			      if( pipe_flag == 1)
			      {
				 // implement_n_pipe(argv);
			      }
			      else
		              {
				  //To execute the external commands
			          execute_external_commands(input_string);
			      }
		      }
		      else if(pid > 0 )
		      {
			      //parent
			     // wait(NULL);
			     waitpid(pid, &status, WUNTRACED);
			      pid=0;
 		      }
		  }
		  else if ( strcmp(input_string, "jobs") == 0 )
		  {
			  job_t *temp = job_head;

			  if(temp == NULL )
				  continue;

			  while(temp)
			  {
				  printf("[%d] Stopped %s\n", temp->pid, temp->command);
				  temp = temp->next;
			  }
		  }
		  else if ( strcmp(input_string, "fg") == 0 )
		  {
			  if(job_head == NULL)
				 continue;

			 job_t *job = job_head;  // bring job to foreground
			 kill(job->pid, SIGCONT); // to resume the process
			 waitpid(job->pid, &status, WUNTRACED ); 

			 //delete at first
			 job_head = job->next;
			 free(job);

			 pid = 0;
		  }
		  else if ( strcmp(input_string, "bg") == 0 )
		  {
			  if(job_head == NULL )
				  continue;

			  job_t *job = job_head;

                          kill(job->pid, SIGCONT);   // continue in background

                          printf("[%d] %s &\n", job->pid, job->command);

                          // delete_at_first()
                          job_head = job->next;
                          free(job);
		  }
          }
        }
}
void extract_external_commands(char **external_commands)
{
	char ch;
	char  buf[50]={'\0'};
	int fd;
	int i=0,j=0;

	//open external_commands file in read mode
	fd= open("external_commands.txt", O_RDONLY);
	if(fd == -1)
	{
		perror("open");
		exit(1);
	}

	while(read(fd, &ch, 1) > 0)
	{
		if(ch != '\n')
		{
			buf[i++]=ch;
		}
		else
		{

			external_commands[j]=calloc(strlen(buf)+1, sizeof(char));
			strcpy(external_commands[j++] , buf);
			external_commands[j]='\0';

			memset(buf,'\0',50);
			i=0;  //start stroing from zeorth index
		}
	}
	/*int T =0;
	while(external_commands[T] != NULL)
	{
		printf("%s\n", external_commands[T]);
		T++;
	}*/  // tp print the command all copied or not in 2d array

}
int check_command_type(char *command)
{
       //printf("The command is %s\n", command);
	//List of builtin commands
	char *builtins[] = {"echo", "printf", "read", "cd", "pwd", "pushd", "popd", "dirs", "let", "eval",
						"set", "unset", "export", "declare", "typeset", "readonly", "getopts", "source",
						"exit", "exec", "shopt", "caller", "true", "type", "hash", "bind", "help", NULL};
        
	int builtin_flag =0;
	int external_flag=0;
	// 1] check the command is builtin or not
	
	for(int i=0; builtins[i] != NULL; i++)
	{
		if(strcmp(command, builtins[i]) == 0)
		{
			builtin_flag = 1;
			break;
		}
	}

	// 2] check the command is external or not
	
	for(int i=0; external_commands[i] != NULL; i++)
        {
                if(strcmp(command, external_commands[i]) == 0)
                {
			external_flag =1;
                        break;
                }
        } 

	// 3] if  the command is not builtin or external then return NO_COMMAND
	if(builtin_flag)
		return BUILTIN;

	if(external_flag)
	      return EXTERNAL;

	return NO_COMMAND;
}
	


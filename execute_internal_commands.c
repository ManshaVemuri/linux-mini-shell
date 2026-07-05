#include"main.h"

void execute_internal_commands( char *input_string)
{
	//printf("Hii i am from the internal_commands file\n");
	//printf("The input_string is %s\n", input_string);
	
	// 1] compare and check your input_string is exit or not
	if(strcmp(input_string, "exit") == 0)
	{
		exit(1);
	}

	// 2] compare and check input_string is pwd or not
	if(strcmp(input_string, "pwd") == 0) //pwd gives currnt working directory path
	{
		char str[100];
		getcwd(str,100); //getcwd is a subfunction of builtin
		printf("%s\n", str);
	}

	// 3] compare and check input_string is cd or not
	if( strncmp(input_string, "cd", 2) == 0 )
	{
		chdir(&input_string[3]);
	} 

	// 4] compare and check your input_string is echo or not
	if( strncmp(input_string, "echo", 4) == 0 )
	{
		// Compare and check your input_string is echo $SHELL or not
		if( strncmp(&input_string[5],"$SHELL", 6) == 0)
		{
			printf("%s \n", getenv("SHELL"));
		}
		// Compare and check your input_string is echo $? or not
		else if( strncmp(&input_string[5], "$?", 2) == 0)
		{
			// need to do
		}
		// Compare and check your input_string is echo $$ or not
		else if( strncmp(&input_string[5], "$$", 2) == 0 )
		{
			printf("%d \n", getpid());
		}
	}
}

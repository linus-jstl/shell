#include "./shell.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "util/linenoise.h"
#include <time.h>
#include <limits.h>


/* buffer to store user input */
char input[BUFFER_SIZE];
/* array to hold information (pids) about child processes */
pid_t children[PIDS_SIZE];

int main(){
	int bg;
	char ** args;
	linenoiseHistorySetMaxLen(20);

	while(1){

		/* wait for input */
		args = parse_cmd(&bg);

		/* if valid input, execute */
		if(args){
			execute_cmd(args,bg);
		}
		else {
			printf("Invalid input\n");
		}

		/* free args */
		free(args);
	}
}

/* parse commands and allocates memory for it */
char ** parse_cmd(int * bg){

	/* Reading from the input using the linenoise library. */
	char directory[PATH_MAX];
	char prompt[PATH_MAX + 32];

	if (getcwd(directory, sizeof(directory)) != NULL) {
		snprintf(prompt, sizeof(prompt), "user@SPR:%s $ ", directory);
	} else {
		snprintf(prompt, sizeof(prompt), "user@SPR $ ");
	}

	char* input_buf = linenoise(prompt);
	if(input_buf != NULL){
		linenoiseHistoryAdd(input_buf);
		strncpy(input,input_buf,BUFFER_SIZE);
		free(input_buf);
	}
	else{
		return NULL;
	}

	/* Setting up args, argc and bg*/
	int argc = 1;
	char ** args = NULL;
	*bg = 0;

	/* parsing arguments */
	char * next = strtok(input," \n");

	/* check for unparsable input */
	if(!next)return NULL;

	/* check if exiting */
	if(!strcmp(next,"exit")){
		shell_exit();
	}

	/* parse */
	args = malloc(sizeof(char**));
	args[0] = next;
	while( (next = strtok(NULL," \n")) ){
		args = realloc(args,sizeof(char**) * (argc + 1));
		args[argc] = next;
		argc++;
	}

	/* check if meant to be executed in the background */
	if(!strcmp(args[argc - 1],"&") && argc > 1){
		*bg = 1;
		args[argc-1] = NULL;
	}
	/* more space to terminate with null pointer */
	else {
		args = realloc(args,sizeof(char**) * (argc + 1));
		args[argc] = NULL;
	}
	return args;
}

/* execute command
 * char *args[]: (arguments)
 * Enthält den Dateinamen des Auszuführenden Programmes und die
 * dazu übergebenen Argumente
 *	args[0]	      --> Dateiname des Programmes
 *	args[1 bis n] --> Argumente
 *	args[n+1]     --> NULL (Nicht wichtig für die Aufgabe)
 * Gleicher Aufgbau wie char * args[] in der main Methode üblich ist
 *
 * int bg: (background)
 * flag ob der Prozess im Hintergrund ausgeführt werden soll oder die Shell
 * auf den Prozess warten soll
 *	0       --> Shell soll auf den Prozess warten
 *	nicht 0 --> Prozess soll im Hintergrund ausgeführt werden
 */
void execute_cmd(char *args[], int bg){

	if (strcmp(args[0], "cd") == 0) {
		const char *target = (args[1] != NULL) ? args[1] : getenv("HOME");
		if (target == NULL || chdir(target) != 0) {
			perror("cd");
		} 
		return;
	}

	if(update_children() >= children_amount){
		printf("Too many processes already running\n");
		return;
	}

	pid_t pid = fork();
	if(pid == 0){
		execvp(args[0], args);
	} else {
		if(!bg){
			waitpid(pid, NULL, 0);
		}
	}

	for (int i = 0; i < PIDS_SIZE; i++) {
		if (children[i] == 0) {
			children[i] = pid;
			return;
		}
	}
}


int update_children(){

	int counter = 0;

	for (int i = 0; i < PIDS_SIZE; i++) {
		pid_t pid = children[i];

		int status;
		pid_t result = waitpid(pid, &status, WNOHANG);

		if (result == 0) {
			counter++;
		} else if (result == pid) {
			children[i] = 0;
		}
	}

	return counter;
}


void shell_exit(){
	clock_t last = clock();
	int i = update_children();
	
	while (i) {
		double elapsed = (double)(clock() - last) / CLOCKS_PER_SEC;

        if (elapsed >= 1.0) {
			if (i > 1) {
				printf("Wait for 1 background process...\n");
			} else {
				printf("Wait for %d background processes...\n", i);
			}
            last = clock();
        }

		i = update_children();
	}

	printf("Shell exiting\n");
	exit(0);
}
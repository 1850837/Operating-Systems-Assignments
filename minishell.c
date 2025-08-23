/*********************************************************************
   Program  : miniShell                   Version    : 1.3
 --------------------------------------------------------------------
   skeleton code for linix/unix/minix command line interpreter
 --------------------------------------------------------------------
   File			: minishell.c
   Compiler/System	: gcc/linux

********************************************************************/

#include <sys/types.h>
#include <sys/wait.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <signal.h>

#define NV 20			/* max number of command tokens */
#define NL 100			/* input buffer size */
char            line[NL];	/* command input buffer */
int jobcounter = 0;

/*
	shell prompt
 */

void prompt(void)
{
  // ## REMOVE THIS 'fprintf' STATEMENT BEFORE SUBMISSION
  fprintf(stdout, "\n msh> ");
  fflush(stdout);
}


/* argk - number of arguments */
/* argv - argument vector from command line */
/* envp - environment pointer */
int main(int argk, char *argv[], char *envp[])
{
   int             frkRtnVal;	    /* value returned by fork sys call */
  char           *v[NV];	        /* array of pointers to command line tokens */
  char           *sep = " \t\n";  /* command line token separators    */
  int             i;		          /* parse index */

    /* prompt for and process one command line at a time  */

  while (1) {			/* do Forever */
    prompt();
    fgets(line, NL, stdin);
    fflush(stdin);

    // This if() required for gradescope
    if (feof(stdin)) {		/* non-zero on EOF  */
      exit(0);
    }
    if (line[0] == '#' || line[0] == '\n' || line[0] == '\000'){
      continue;			/* to prompt */
    }

    int amp = -2;
    int finalBool = 0;

    v[0] = strtok(line, sep);
    for (i = 1; i < NV; i++) {

      v[i] = strtok(NULL, sep);
      if (v[i] == NULL){
        //checking if amp was the last element
        if (amp == i-1){
          finalBool = 1;
        }

	      break;
        //at this point, we should have the correct value of amp, as well as an int I'm treating as a bool to confirm the final place in the token
      }

      //every loop needs to reestablish this after the break
      amp = -2;
      finalBool = 0;

      //detecting background commands
      if (v[i][0] == '&'){    //this finds ampersands, but doesn't garauntee it's the final part of the token
        amp = i;
      }

      //testing tokens
      // int j;
      // printf("v[%d] is ", i);
      // for (j = 0; j < strlen(v[i]); j++){
      //   printf("%c", v[i][j]);
      // }
      // printf("\n");

    }
    /* assert i is number of tokens + 1 */

    printf("amp = %d and bool = %d\n", amp, finalBool);

    /* fork a child process to exec the command in v[0] */
    switch (frkRtnVal = fork()) {
      case -1:			/* fork returns error to parent process */
      {
	      break;
      }
      case 0:			/* code executed only by child process */
      {
        //this line removes the ampersand and allows the process to run normally
        if (amp > -1 && finalBool == 1){
          v[amp] = NULL;
        }

        jobcounter++;         //this isn't iterating past 1, hmm

        printf("[%d] %d\n", jobcounter, getpid());

	      execvp(v[0], v);
      }
      default:			/* code executed only by parent process */
      {
      	wait(0);
        // REMOVE PRINTF STATEMENT BEFORE SUBMISSION
        // printf("amp = %d and bool = %d\n", amp, finalBool);

        printf("%s done \n", v[0]);
    	  break;
      }
    }				/* switch */
  }				/* while */
}				/* main */

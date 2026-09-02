/*****************************************************************************
* CS481 - Operating Systems
* Name: Leonardo Sabetta
* Section: H1
* Description: graysh.c - An implementation of a basic shell tool.
* e-Ack: Yes
******************************************************************************/

#define _POSIX_C_SOURCE 1
#include <linux/limits.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#define CHAR_SIZE 1
#define CMD_MAX 1024

/*
 * Takes a string, command_line, and fills the array _argv with pointers
 * to each token in the string. Each token will thus be a NULL-terminated
 * string. Modifies command_line.
 *
 * Returns the number of tokens.
 *
 * Note that this function assumes command_line ends with a '\n';
 * this is probably the case if you carefully read it using fgets.
 */
int parse(char *_argv[], char *command_line) {
    int i;
    char *saveptr = NULL;

    size_t len = strlen(command_line);
    if (len > 0 && len < CMD_MAX) {
        command_line[len - 1] = '\0';
    }

    /* strtok_r is thread-safe; strtok is not. */
    _argv[0] = strtok_r(command_line, " ", &saveptr);

    /* Careful with those buffer sizes! */
    for (i = 0; i + 1 < ARG_MAX && _argv[i]; i++) {
        _argv[i + 1] = strtok_r(NULL, " ", &saveptr);
    }

    return i;
}

int main (int argc, char *argv[]) {
    /* Be careful using these sized arrays! */
    char  command_line[CMD_MAX];
    char *_argv[ARG_MAX];
    while (true) {
        int count;
        /* Notice that the prompt is output into standard error! */
        fprintf(stderr, "$ ");

        /* You need to read each command line from stdin. */
        /*
        * This is how you parse the command line into an
        * array of string pointers.
        */
       if (NULL == fgets(command_line,CMD_MAX,stdin)) {
           break;
       }
       count = parse(_argv, command_line);
        if (0 == count) {
            continue;
        }
       /*
       * You need to properly exec the command line; here we
       * merely print as an example.
       */
      int background = 0;
      if (0 == strncmp(_argv[count-1],"&",CHAR_SIZE)) {
          background = 1;
          _argv[count-1] = NULL;
          count --;
        }
        if (0 == count) {
            continue;
        }
        int pid = fork();
        if (0 == pid) {
            execve(_argv[0],_argv,NULL);
            perror("execve");
            _exit(1);
        }
        else if (-1 == pid) {
            perror("fork");
        }
        else {
            if (!background) {
                if (-1 == wait(NULL)) {
                    perror("wait");
                }
            }
        }
    }
    fprintf(stderr, "\n");
    _exit(EXIT_SUCCESS);
}

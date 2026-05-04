#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_INPUT 1024
#define MAX_ARGS  64

void execute(char *input) {
    char *args[MAX_ARGS];
    int i = 0;

    // Split input into tokens
    args[i] = strtok(input, " ");
    while (args[i] != NULL) {
        i++;
        args[i] = strtok(NULL, " ");
    }

    pid_t pid = fork();  // create child process

    if (pid == 0) {
        // Child: execute the command
        if (execvp(args[0], args) == -1) {
            printf("Command not found: %s\n", args[0]);
            exit(1);
        }
    } else {
        // Parent: wait for child to finish
        wait(NULL);
    }
}

int main() {
    char input[MAX_INPUT];

    while (1) {
        printf("myshell> ");
        fflush(stdout);

        if (!fgets(input, MAX_INPUT, stdin)) break;
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) break;
        if (strlen(input) == 0) continue;

        execute(input);
    }

    return 0;
}

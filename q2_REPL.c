#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdio.h>

#define WELCOME_MSG "Welcome to ENSEA Tiny Shell.\nType 'exit' to quit.\n"
#define PROMPT "enseash % "
#define BUFSIZE 128

static void print_wlcm(void)
{
    // Display the welcome message without the null terminator
    write(STDOUT_FILENO, WELCOME_MSG, sizeof(WELCOME_MSG) - 1);
}

static void print_prompt(void)
{
    write(STDOUT_FILENO, PROMPT, sizeof(PROMPT) - 1);
}

int main()
{
    char buffer[BUFSIZE];
    ssize_t ret;
    pid_t pid;
    int status;

    print_wlcm();

    while (1)
    {
        print_prompt();

        // Read the command and reserve space for the null terminator
        ret = read(STDIN_FILENO, buffer, BUFSIZE - 1);

        // Check for EOF or a reading error
        if (ret <= 0)
        {
            break;
        }

        // Replace the newline character with a null terminator
        if (buffer[ret - 1] == '\n')
        {
            buffer[ret - 1] = '\0';
        }
        else
        {
            buffer[ret] = '\0';
        }

        // Skip empty commands
        if (buffer[0] == '\0')
        {
            continue;
        }

        // Create a child process
        pid = fork();

        if (pid == -1)
        {
            perror("fork");
        }
        else if (pid == 0) // Child process
        {
            execlp(buffer, buffer, (char *)NULL);

            // Executed only if execlp fails
            perror("execlp");
            exit(EXIT_FAILURE);
        }
        else // Parent process
        {
            // Wait for the child process to finish
            wait(&status);
        }
    }

    return 0;
}
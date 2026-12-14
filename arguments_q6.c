#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdio.h>
#include <string.h>

#define WELCOME_MSG "Welcome to ENSEA Tiny Shell.\nType 'exit' to quit.\n"
#define BYE_MSG "Bye bye... \n"
#define NEW_LINE "\n"
#define EXIT_COMMAND "exit"
#define PROMPT "enseash % "
#define BUFSIZE 128
#define MAX_ARGS 64



static void print_wlcm(void) 
{
    write(STDOUT_FILENO, WELCOME_MSG, sizeof(WELCOME_MSG) - 1);
}

static void print_prompt(int status, int has_status)
{
    char message[BUFSIZE];
    int length;

    if (has_status == 0) //no status to display
    {
        write(STDOUT_FILENO, PROMPT, sizeof(PROMPT) - 1); // Display the prompt without the null terminator
    }
    
    else if (WIFEXITED(status))
    {
        length = sprintf(message, "enseash [exit:%d] %% ",
                         WEXITSTATUS(status)); // Format the exit status message

        write(STDOUT_FILENO, message, length); // Display the exit status message
    }
    else if (WIFSIGNALED(status))
    {
        length = sprintf(message, "enseash [sign:%d] %% ",
                         WTERMSIG(status)); // Format the signal termination message

        write(STDOUT_FILENO, message, length); // Display the signal termination message
    }
}

static void print_bye(void)
{
    write(STDOUT_FILENO,BYE_MSG,sizeof(BYE_MSG)-1);
}

static int is_exit(const char *command)
{
    return strncmp(command, EXIT_COMMAND,sizeof(EXIT_COMMAND)) == 0;
}






static int parse_arguments(char *buffer, char *args[])
{
    int argc = 0;
    int i = 0;

    while (buffer[i] != '\0')
    {
        if (buffer[i] == ' ' || buffer[i] == '\t') 
        {
            buffer[i] = '\0'; //replace the space or tab character with a null terminator
            i++;
        }
        else
        {
            if (argc == MAX_ARGS - 1) //check if the maximum number of arguments has been reached
                return -1;

            args[argc] = &buffer[i]; //store the address of the argument in the args array
            argc++;

            while (buffer[i] != ' ' &&
                   buffer[i] != '\t' &&
                   buffer[i] != '\0') //skip the characters of the argument until a space, tab or null terminator is found
            {
                i++;
            }
        }
    }

    args[argc] = NULL;

    return argc;
}

int main()
{
    char buffer[BUFSIZE];
    ssize_t ret;
    pid_t pid;
    int status = 0;
    int has_status = 0;

    print_wlcm(); //print the welcome message

    while (1) //infinite loop to read commands from the user
    {
        print_prompt(status, has_status); // Display the prompt with the exit status if available

        ret = read(STDIN_FILENO, buffer, BUFSIZE - 1);

        if (ret == 0) //check if the user pressed Ctrl+D
        {
            write(STDOUT_FILENO, NEW_LINE , sizeof(NEW_LINE)-1);
            break;

        } else if  (ret < 0){
            perror("read");
            break;
        }

        if (buffer[ret - 1] == '\n') //replace the newline character with a null terminator
        {
            buffer[ret - 1] = '\0';
        }
        else
        {
            buffer[ret] = '\0'; //add a null terminator at the end of the buffer
        }

        if (buffer[0] == '\0')
        {
            continue;
        }

        if (is_exit(buffer)){
            break;
        }

       char *args[MAX_ARGS];
       int argc = parse_arguments(buffer, args);

        if (argc <= 0)
        {
            continue;
        }

        pid = fork(); //create a new process to execute the command entered by the user

        if (pid == -1) //check if the fork failed
        {
            perror("fork");
        }
        else if (pid == 0) //child process
        {
            execvp(args[0], args); //execute the command entered by the user
            perror("execvp"); //if the command is not found, print an error message
            exit(EXIT_FAILURE);

        }
        else
    {
        if (wait(&status) != -1)
        {
            has_status = 1;
        }
        else
        {
            perror("wait");
        }
    }
    }
    print_bye(); //print the goodbye message
    return 0;
}
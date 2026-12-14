#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <fcntl.h>
#include <sys/stat.h> 

#define WELCOME_MSG "Welcome to ENSEA Tiny Shell.\nType 'exit' to quit.\n"
#define BYE_MSG "Bye bye... \n"
#define NEW_LINE "\n"
#define EXIT_COMMAND "exit"
#define PROMPT "enseash % "
#define BUFSIZE 128
#define MAX_ARGS 64
#define MS_PER_SECOND 1000L
#define NS_PER_MS 1000000L

#define INPUT_REDIRECT "<"
#define OUTPUT_REDIRECT ">"

#define OPERATOR_SIZE 2   // the > or < + "\0"
#define OUTPUT_FLAGS (O_WRONLY | O_CREAT | O_TRUNC) // write , create , empty
#define OUTPUT_PERM (S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH) 


static void print_wlcm(void) 
{
    write(STDOUT_FILENO, WELCOME_MSG, sizeof(WELCOME_MSG) - 1);
}

static void print_prompt(int status, int has_status, long elapsed_ms)
{
    char message[BUFSIZE];
    int length;

    if (has_status == 0)
    {
        write(STDOUT_FILENO, PROMPT, sizeof(PROMPT) - 1);
    }
    else if (WIFEXITED(status))
    {
        length = sprintf(message, "enseash [exit:%d |%ld ms] %% ",
                         WEXITSTATUS(status), elapsed_ms);

        write(STDOUT_FILENO, message, length);
    }
    else if (WIFSIGNALED(status))
    {
        length = sprintf(message, "enseash [sign:%d |%ld ms] %% ",
                         WTERMSIG(status), elapsed_ms);

        write(STDOUT_FILENO, message, length);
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



long get_elapsed_ms(struct timespec start, struct timespec end)
{
    return (end.tv_sec - start.tv_sec) * MS_PER_SECOND
         + (end.tv_nsec - start.tv_nsec) / NS_PER_MS;
}

static void apply_redirections(char *args[] , int argc){
    for (int i = 0; i<argc -1; i++){
        int fd;
        int target;

        if (strncmp(args[i], OUTPUT_REDIRECT, OPERATOR_SIZE) == 0){
            fd = open(args[i+1], OUTPUT_FLAGS,OUTPUT_PERM);
            target  = STDOUT_FILENO;
        } else if (strncmp(args[i], INPUT_REDIRECT, OPERATOR_SIZE) == 0){
            fd = open(args[i+1], O_RDONLY);
            target  = STDIN_FILENO;
        } else{
            continue; 
        } 
        if (fd == -1){
            perror(args[i+1]);
            exit(EXIT_FAILURE);
        }
        dup2(fd, target);
        close(fd);
        args[i] = NULL;

    }
}


int main()
{
    char buffer[BUFSIZE];
    ssize_t ret;
    pid_t pid;
    int status = 0;
    int has_status = 0;
    long elapsed_ms = 0;
    struct timespec start_time, end_time;

    print_wlcm(); //print the welcome message

    while (1) //infinite loop to read commands from the user
    {
        print_prompt(status, has_status, elapsed_ms);; // Display the prompt with the exit status if available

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
        
        
        clock_gettime(CLOCK_MONOTONIC, &start_time); // start timer before forking


        pid = fork(); //create a new process to execute the command entered by the user

        if (pid == -1) //check if the fork failed
        {
            perror("fork");
        }
        else if (pid == 0) //child process
        {
            apply_redirections(args, argc);
            execvp(args[0], args); //execute the command entered by the user
            perror("execvp"); //if the command is not found, print an error message
            exit(EXIT_FAILURE);

        }
        

        else
        {
            if (wait(&status) != -1)
            {
                clock_gettime(CLOCK_MONOTONIC, &end_time);

                elapsed_ms = get_elapsed_ms(start_time, end_time);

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
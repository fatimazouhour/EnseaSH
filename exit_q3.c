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

static void print_wlcm(void)
{
    write(STDOUT_FILENO, WELCOME_MSG, sizeof(WELCOME_MSG) - 1);
}

static void print_prompt(void)
{
    write(STDOUT_FILENO, PROMPT, sizeof(PROMPT) - 1);
}

static void print_bye(void)
{
    write(STDOUT_FILENO,BYE_MSG,sizeof(BYE_MSG)-1);
}

static int is_exit(const char *command)
{
    return strncmp(command, EXIT_COMMAND,sizeof(EXIT_COMMAND)) == 0;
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

        ret = read(STDIN_FILENO, buffer, BUFSIZE - 1);

        if (ret == 0)
        {
            write(STDOUT_FILENO, NEW_LINE , sizeof(NEW_LINE)-1);
            break;

        } else if  (ret < 0){
            perror("read");
            break;
        }

        if (buffer[ret - 1] == '\n')
        {
            buffer[ret - 1] = '\0';
        }
        else
        {
            buffer[ret] = '\0';
        }

        if (buffer[0] == '\0')
        {
            continue;
        }

        if (is_exit(buffer)){
            break;
        }

        pid = fork();

        if (pid == -1)
        {
            perror("fork");
        }
        else if (pid == 0)
        {
            execlp(buffer, buffer, (char *)NULL);
            perror("execlp");
            exit(EXIT_FAILURE);
        }
        else
        {
            wait(&status);
        }
    }
    print_bye();
    return 0;
}
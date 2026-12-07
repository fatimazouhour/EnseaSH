#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define WELCOME_MSG "Welcome to ENSEA Tiny Shell.\nType 'exit' to quit.\n"
#define PROMPT "enseash % "

static void print_wlcm(void){
    write(STDOUT_FILENO, WELCOME_MSG,strlen(WELCOME_MSG)); // Display the welcome message without the null terminator
}

static void print_prompt(void){
    write(STDOUT_FILENO,PROMPT,strlen(PROMPT)); // Display the prompt without the null terminator
}

int main(){
    print_wlcm();
    print_prompt();
}

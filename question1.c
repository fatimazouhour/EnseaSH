#include <sys/types.h>
#include <unistd.h>

int main()
{
    char message[] = "Bienvenue dans le Shell ENSEA.\nPour quitter, tapez 'exit'.\n";
    char prompt[] = "enseash % ";

    write(STDOUT_FILENO, message, sizeof(message) - 1);
    write(STDOUT_FILENO, prompt, sizeof(prompt) - 1);

    return 0;
}
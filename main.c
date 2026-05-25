/* 
Name          : Abhijit Awasare
Project Title : Mini Shell (Linux Shell Implementation)

Description   :
    This project implements a basic Linux shell using C programming.
    It supports execution of both built-in and external commands.
    The shell also provides features like piping, job control,
    signal handling, and dynamic prompt change.

    The shell continuously takes user input, processes commands,
    and executes them similar to a real terminal environment.

    Responsibilities :
        1. Read and parse user input
        2. Identify command type (Built-in / External)
        3. Execute built-in commands (cd, pwd, echo, exit, etc.)
        4. Execute external commands using fork and exec
        5. Handle multiple commands using pipe (|)
        6. Manage background and foreground processes (jobs, fg, bg)
        7. Handle signals (Ctrl+C, Ctrl+Z, child termination)
        8. Maintain job list using linked list
        9. Support dynamic prompt change (PS1)

*/

#include "main.h"   // header file

char prompt[25] = "minishell$";   // default shell prompt

int main()
{
    system("clear");   // clear terminal screen

    char input_string[100];   // store user input

    // signal handlers
    signal(SIGINT, signal_handler);   // handle Ctrl+C
    signal(SIGTSTP, signal_handler);  // handle Ctrl+Z

    // start shell input
    scan_input(prompt, input_string);

    return 0;   // end program
}
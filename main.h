#ifndef MAIN_H   // avoid multiple inclusion
#define MAIN_H

#include <stdio.h>      // standard I/O
#include <string.h>     // string functions
#include <stdlib.h>     // memory, exit
#include <stdio_ext.h>  // extra stdio functions
#include <sys/types.h>  // system data types
#include <sys/stat.h>   // file status
#include <fcntl.h>      // file control
#include <unistd.h>     // system calls
#include <signal.h>     // signal handling
#include <sys/wait.h>   // process control

// global variables
extern char *builtins[];              // builtin commands
extern char *external_commands[153];  // external commands list
extern char prompt[25];               // shell prompt
extern int pid;                       // process id
extern int st;                        // status

// macros
#define BUILTIN     1   // builtin command
#define EXTERNAL    2   // external command
#define NO_COMMAND  3   // no command

// colors
#define ANSI_COLOR_RED     "\x1b[31m"   // red
#define ANSI_COLOR_GREEN   "\x1b[32m"   // green
#define ANSI_COLOR_YELLOW  "\x1b[33m"   // yellow
#define ANSI_COLOR_BLUE    "\x1b[34m"   // blue
#define ANSI_COLOR_MAGENTA "\x1b[35m"   // magenta
#define ANSI_COLOR_CYAN    "\x1b[36m"   // cyan
#define ANSI_COLOR_RESET   "\x1b[0m"    // reset color

// functions
void scan_input(char *prompt, char *input_string);   // take input
void get_command(char *input_string, char *cmd);     // extract command
void copy_change(char *prompt, char *input_string);  // change prompt

int check_command_type(char *command);   // check command type

void echo(char *input_string, int status);              // echo command
void execute_internal_commands(char *input_string);     // builtin exec
void execute_external_commands(char *input_string);     // external exec

void execute_pipe(char *input);         // pipe handling
void signal_handler(int sig_num);       // signal handling
void extract_external_commands(char **external_commands); // get commands

void insert_at_last(int pid, char *cmd);   // add job
void delete_job(int pid);                  // delete job
void print_list();                         // print jobs

void fg_command();   // foreground
void bg_command();   // background

#endif   // end
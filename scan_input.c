#include "main.h"

char *external_commands[153];   // store external commands
int pid = 0, st = 0;           // process id and status

// job structure
typedef struct job
{
    int pid;
    char name[50];
    int status; 
    struct job *next;
}job_t;

job_t *head = NULL;   // head of job list

//--------------------------------------------------------------------------------
void scan_input(char *prompt, char *input_string)
{
    signal(SIGINT, signal_handler);    // handle Ctrl+C
    signal(SIGTSTP, signal_handler);   // handle Ctrl+Z
    signal(SIGCHLD, signal_handler);   // handle child process

    char cmd[100];

    extract_external_commands(external_commands);  // load external commands

    while(1)   // infinite loop
    {
        printf(ANSI_COLOR_GREEN "%s " ANSI_COLOR_RESET, prompt);  // print prompt

        scanf("%[^\n]",input_string);   // read input
        getchar();                     // clear buffer

        if(strlen(input_string) == 0)   // empty input
            continue;

        if(strncmp(input_string, "PS1=", 4) == 0)   // change prompt
        {
            copy_change(prompt, input_string);
            continue;
        }

        if(strchr(input_string, '|') != NULL)   // check pipe
        {
            execute_pipe(input_string);   // execute pipe
            continue;
        }
        else
        {
            get_command(input_string, cmd);   // extract command

            int type = check_command_type(cmd);  // check type

            if(type == BUILTIN)
                execute_internal_commands(input_string);   // run builtin
            else if(type == EXTERNAL)
                execute_external_commands(input_string);   // run external
            else
                printf("Command not found\n");   // invalid command
        }
    }
}

//--------------------------------------------------------------------------------
void get_command(char *input_string, char *cmd)
{
    int i = 0;

    while (input_string[i] != ' ' && input_string[i] != '\0') // copy till space
    {
        cmd[i] = input_string[i];
        i++;
    }
    cmd[i] = '\0';
}

//--------------------------------------------------------------------------------
int check_command_type(char *cmd)
{
    int i = 0;

    while (builtins[i] != NULL)   // check builtin commands
    {
        if(strcmp(cmd, builtins[i]) == 0)
            return BUILTIN;   // found in builtin
        i++;
    }

    for(i = 0; external_commands[i] != NULL; i++)   // check external commands
    {
        if(strcmp(cmd, external_commands[i]) == 0)
            return EXTERNAL;   // found in external
    }

    return NO_COMMAND;   // not found
}

//--------------------------------------------------------------------------------
void extract_external_commands(char **external_commands)
{
    int fd = open("ext_commands.txt", O_RDONLY);   // open file

    if(fd < 0)   // check open error
    {
        perror("open");
        external_commands[0] = NULL;
        return;
    }

    char buffer[2048];

    int byte_read = read(fd, buffer, sizeof(buffer) - 1);  // read data

    if(byte_read < 0)   // check read error
    {
        perror("read");
        external_commands[0] = NULL;
        close(fd);
        return;
    }

    buffer[byte_read] = '\0';   // end string

    int i = 0;
    char *token = strtok(buffer, "\n");   // split by newline

    while (token != NULL && i < 152)
    {
        external_commands[i] = strdup(token);  // store command
        i++;
        token = strtok(NULL, "\n");
    }
    
    external_commands[i] = NULL;   // end list

    close(fd);   // close file
}

//--------------------------------------------------------------------------------
void execute_external_commands(char *input_string)
{
    char *argv[50];
    int i = 0;

    char temp[100];
    strncpy(temp, input_string, sizeof(temp));  // copy input
    temp[sizeof(temp) - 1] = '\0';

    char *token = strtok(temp, " ");  // split arguments

    while(token != NULL)
    {
        argv[i++] = token;   // store args
        token = strtok(NULL, " ");
    }

    argv[i] = NULL;   // end args

    if(argv[0] == NULL)   // no command
        return;
        
    pid = fork();   // create child process

    if(pid == 0)   // child process
    {
        signal(SIGINT, SIG_DFL);   // default Ctrl+C
        signal(SIGTSTP, SIG_DFL);  // default Ctrl+Z

        execvp(argv[0], argv);   // execute command

        perror("exec failed");   // error if exec fails
        exit(1);
    }
    else if(pid > 0)   // parent process
    {
        int status;

        waitpid(pid, &status, WUNTRACED);  // wait for child

        if(WIFSTOPPED(status))   // if stopped (Ctrl+Z)
            insert_at_last(pid, input_string);  // add to job list

        st = status;   // store status
        pid = 0;
    }
    else
    {
        perror("fork failed");   // fork error
    }
}

//--------------------------------------------------------------------------------
void execute_internal_commands(char *input_string)
{
    if(strncmp(input_string, "exit", 4) == 0)
        exit(0);   // exit shell

    else if(strncmp(input_string, "pwd", 3) == 0)
    {
        char cwd[100];
        getcwd(cwd, sizeof(cwd));   // get current directory
        printf(ANSI_COLOR_BLUE"%s\n"ANSI_COLOR_RESET, cwd);        // print path
    }
    else if(strncmp(input_string, "cd", 2) == 0)
    {
        if(chdir(input_string + 3) == -1)
        perror("cd");

        char buffer[100];
        getcwd(buffer, sizeof(buffer));
        printf(ANSI_COLOR_BLUE"%s\n"ANSI_COLOR_RESET, buffer);        // printing the changed directory path
    }
    else if(strncmp(input_string, "echo", 4) == 0)
        echo(input_string, st);   // call echo

    else if(strncmp(input_string, "jobs", 4) == 0)
        print_list();   // show jobs

    else if(strncmp(input_string, "fg", 2) == 0)
        fg_command();   // foreground

    else if(strncmp(input_string, "bg", 2) == 0)
        bg_command();   // background
}

//--------------------------------------------------------------------------------
void echo(char *input_string, int status)
{
    if(strlen(input_string) <= 5)   // only "echo"
    {
        printf("\n");   // print empty line
        return;
    }

    char *arg = input_string + 5;   // get argument after "echo "

    if(strcmp(arg, "$$") == 0)
        printf("%d\n", getpid());   // print process id

    else if(strcmp(arg, "$?") == 0)
        printf("%d\n", WEXITSTATUS(status));  // print last status

    else if(strcmp(arg, "$SHELL") == 0)
    {
        char path[100];
        getcwd(path, sizeof(path));   // get current directory
        printf("%s\n", path);
    }
    else
        printf("Command not found\n");  // print normal text
}

//--------------------------------------------------------------------------------
void signal_handler(int sig_num)
{
    if(sig_num == SIGINT)   // Ctrl+C
    {
        if(pid > 0)
            kill(pid, SIGINT);   // send signal to child
        else
        {
            printf(ANSI_COLOR_GREEN "\n%s " ANSI_COLOR_RESET, prompt); // print prompt
            fflush(stdout);   // flush output
        }
            

    }
    else if(sig_num == SIGTSTP)   // Ctrl+Z
    {
        if(pid == 0)   // no running process
        {
            printf(ANSI_COLOR_GREEN "\n%s " ANSI_COLOR_RESET, prompt); // print prompt
            fflush(stdout);   // flush output
        }
    }
    else if(sig_num == SIGCHLD)   // child finished
    {
        int child_pid;

        while((child_pid = waitpid(-1, &st, WNOHANG)) > 0) // check all children
            delete_job(child_pid);   // remove from job list
    }
}

//--------------------------------------------------------------------------------
void copy_change(char *prompt, char *input_string)
{
    if(strncmp(input_string, "PS1=", 4) == 0)   // check PS1 command
    {
        if(strchr(input_string, ' ') != NULL)   // space not allowed
        {
            printf("Invalid format. Use PS1=NEW_PROMPT\n");
            return;
        }

        strcpy(prompt, input_string + 4);  // update prompt
    }
}

//--------------------------------------------------------------------------------
void insert_at_last(int pid, char *cmd)
{
    job_t *new = malloc(sizeof(job_t));  // create new node

    if(new == NULL)   // check malloc
    {
        perror("malloc");
        return;
    }

    new->pid = pid;            // store pid
    strcpy(new->name, cmd);    // store command
    new->next = NULL;          // next is NULL

    if(head == NULL)           // if list empty
        head = new;
    else
    {
        job_t *temp = head;

        while(temp->next != NULL)   // go to last node
            temp = temp->next;

        temp->next = new;   // insert at end
    }

    new->status = 1;
    printf("\n\tStopped \t %s\n", cmd);  // print message
}

//--------------------------------------------------------------------------------
void delete_job(int pid)
{
    job_t *temp = head;   // start from head
    job_t *prev = NULL;   // previous node

    if(temp == NULL)      // if list empty
        return;

    if(temp->pid == pid)  // if first node match
    {
        head = temp->next; // move head
        free(temp);        // delete node
        return;
    }

    while(temp != NULL && temp->pid != pid) // search node
    {
        prev = temp;        // move prev
        temp = temp->next;  // move temp
    }

    if(temp == NULL)       // not found
        return;

    prev->next = temp->next; // unlink node
    free(temp);              // delete node
}

//--------------------------------------------------------------------------------
void print_list()
{
    job_t *temp = head;   // start from head

    if(temp == NULL)      // if no jobs
        return;

    int job_no = 1;       // job counter

     while(temp != NULL)
    {
        if(temp->status == 1)
            printf("[%d] \tStopped \t%s\n", job_no, temp->name);
        else
            printf("[%d] \tRunning \t%s\n", job_no, temp->name);

        temp = temp->next;
        job_no++;
    }
}

//--------------------------------------------------------------------------------
void fg_command()
{
    if(head == NULL)   // no jobs
    {
        printf("bash: fg: current: no such job\n");
        return;
    }
    job_t *temp = head;
    job_t *prev = NULL;

    int job_no = 1;   // track job id
    int last_job_no = 1;

    while(temp->next != NULL)  // go to last job
    {
        prev = temp;
        temp = temp->next;
        job_no++;
    }

    last_job_no = job_no;

    pid = temp->pid;   // get pid

    printf("[%d]\t%s\n",last_job_no, temp->name);  // print command

    if(prev == NULL)
        head = NULL;          // only one job
    else
        prev->next = NULL;    // remove last job

    kill(pid, SIGCONT);   // resume process

    waitpid(pid, &st, WUNTRACED);  // wait for process
    pid = 0; // reseting the pid

    // if(WIFSTOPPED(st))       // if stopped again
    //     insert_at_last(fg_pid, temp->name);

    free(temp);              // free memory
}

//--------------------------------------------------------------------------------
void bg_command()
{
    if(head == NULL)   // no jobs
    {
        printf("bash: bg: current: no such job\n");
        return;
    }

    job_t *temp = head;

    int job_no = 1;
    while(temp->next != NULL)   // go to last job
    {
        temp = temp->next;
        job_no++;
    }

    pid = temp->pid;   // get pid

    temp->status = 0;

    printf("[%d]\t %s &\n",job_no, temp->name);  // print job

    kill(pid, SIGCONT);   // resume in background
    pid = 0; // reseting the pid 
}

//--------------------------------------------------------------------------------
void execute_pipe(char *input)
{
    char *commands[10];
    int n = 0;

    char *token = strtok(input, "|");  // split by pipe

    while(token != NULL)
    {
        commands[n++] = token;   // store each command
        token = strtok(NULL, "|");
    }

    int prev_fd = -1;   // previous pipe fd

    for(int i = 0; i < n; i++)
    {
        int fd[2];

        if(i < n - 1)
            pipe(fd);   // create pipe

        int pid = fork();  // create process

        if(pid == 0)   // child
        {
            if(prev_fd != -1)   // input from previous pipe
            {
                dup2(prev_fd, 0);
                close(prev_fd);
            }

            if(i < n - 1)   // output to next pipe
            {
                close(fd[0]);
                dup2(fd[1], 1);
                close(fd[1]);
            }

            char *argv[50];
            int j = 0;

            char *cmd = strtok(commands[i], " "); // split args
            while(cmd != NULL)
            {
                argv[j++] = cmd;
                cmd = strtok(NULL, " ");
            }
            argv[j] = NULL;

            execvp(argv[0], argv);  // execute command

            perror("exec failed");
            exit(1);
        }

        if(prev_fd != -1)
            close(prev_fd);   // close old pipe

        if(i < n - 1)
        {
            close(fd[1]);
            prev_fd = fd[0];  // save for next
        }
    }

    for(int i = 0; i < n; i++)
        wait(NULL);   // wait all processes
}
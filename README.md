# 🚀 MiniShell - Linux Shell Implementation in C

MiniShell is a custom Linux shell developed using **C Programming** that provides a real terminal-like experience by supporting built-in commands, external commands, piping, job control, signal handling, and dynamic prompt management.

---

## 📌 Features

- Execute Built-in Commands (`cd`, `pwd`, `echo`, `jobs`, `fg`, `bg`, `exit`)
- Execute External Linux Commands
- Pipe (`|`) Support for Multiple Commands
- Foreground & Background Process Management
- Signal Handling (`Ctrl+C`, `Ctrl+Z`, `SIGCHLD`)
- Dynamic Prompt Change (`PS1`)
- Linked List based Job Management
- Command Parsing & Validation
- User-friendly CLI Interface

---

## ⚙️ Technologies Used

- C Programming
- Linux System Calls
- Process Management
- Signal Handling
- Linked List
- File Handling
- Dynamic Memory Allocation

---

## 🧠 Concepts Applied

- `fork()`
- `execvp()`
- `waitpid()`
- `pipe()`
- `dup2()`
- Signal Handling
- Job Control
- Command Parsing

---

## 📂 Project Structure
.
├── main.c
├── main.h
├── scan_input.c
├── built_in_commands.c
├── ext_commands.txt
├── Makefile
└── README.md


# 🚀 MiniShell - Linux Shell Implementation in C

MiniShell is a custom Linux shell developed using **C Programming** that provides a real terminal-like experience by supporting built-in commands, external commands, piping, job control, signal handling, and dynamic prompt management.

---

## 📌 Features

- Execute Built-in Commands (`cd`, `pwd`, `echo`, `jobs`, `fg`, `bg`, `exit`)
- Execute External Linux Commands
- Pipe (`|`) Support for Multiple Commands
- Foreground & Background Process Management
- Signal Handling (`Ctrl+C`, `Ctrl+Z`, `SIGCHLD`)
- Dynamic Prompt Change (`PS1`)
- Linked List based Job Management
- Command Parsing & Validation
- User-friendly CLI Interface

---

## ⚙️ Technologies Used

- C Programming
- Linux System Calls
- Process Management
- Signal Handling
- Linked List
- File Handling
- Dynamic Memory Allocation

---

## 🧠 Concepts Applied

- `fork()`
- `execvp()`
- `waitpid()`
- `pipe()`
- `dup2()`
- Signal Handling
- Job Control
- Command Parsing

---

## 📂 Project Structure
.
├── main.c
├── main.h
├── scan_input.c
├── built_in_commands.c
├── ext_commands.txt
├── Makefile
└── README.md


▶️ Compilation
gcc *.c

▶️ Execution
./a.out

💻 Sample Commands
minishell$ pwd
minishell$ ls -l
minishell$ cd ..
minishell$ echo $$
minishell$ sleep 20
minishell$ jobs
minishell$ fg
minishell$ bg
minishell$ ls -l | grep .c | wc

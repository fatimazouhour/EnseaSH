# EnseaSH — System Programming Lab

**Authors:** Badreddine Bouchareb and Fatima Zouhour  
**Environment:** Ubuntu (WSL), GCC

## Objective

Create a small Linux shell in C that reads and executes user commands.

## Question 1 — Welcome message and prompt

File: `welcome_prompt_q1.c`

We use `write()` with `STDOUT_FILENO` to display the welcome message and the prompt. Two functions, `print_wlcm()` and `print_prompt()`, separate these operations.

```bash
gcc -Wall welcome_prompt_q1.c -o enseash
./enseash
```

Initial welcome message test:

![Question 1 — Initial test](screenshots/q1_welcome_test.png)

The complete welcome message is visible in the Q2 fortune test below.

## Question 2 — REPL

File: `q2_REPL.c`

- **2.a — Read:** `read()` stores the command in a 128-byte buffer. We replace the final `\n` with `\0` when present, or append `\0` otherwise.
- **2.b — Execute:** `fork()` creates a child process. The child uses `execlp()` to execute the command. If execution fails, `perror()` displays the error and the child exits.
- **2.c — Repeat:** The parent uses `wait()` to wait for the child. The `while` loop displays the prompt again.

```bash
gcc -Wall q2_REPL.c -o enseash
./enseash
```

### Tests

Input reading and display:

![Read and write test](screenshots/q2_read_write_test.png)

`ls` lists the files. `ls ls` fails because arguments are not supported yet. The shell returns to the prompt in both cases.

![Command execution test](screenshots/q2_ls_error_test.png)

After installing `fortune` with `sudo apt install fortune-mod fortunes`, the command displays a quotation and returns to the prompt.

![Fortune test](screenshots/q2_fortune_test.png)


## Question 3 — Exit with `exit` or Ctrl+D
 
File: `exit_q3.c`
 
- **`exit` command:** after reading the line, `is_exit()` compares it with `"exit"` using `strncmp()`. We pass `sizeof(EXIT_COMMAND)`, which includes the final `\0`, so only the exact word `exit` matches (`exitfoo` does not). The loop then stops with `break`.
- **Ctrl+D:** Ctrl+D does not send a character; it signals the end of input. `read()` then returns `0`. We print a new line (the cursor is still after the prompt) and leave the loop.
- **Read error:** if `read()` returns a negative value, `perror()` displays the error and the shell stops.
- **Goodbye message:** both ways out lead to the same place after the loop, where `print_bye()` displays `Bye bye...` once.
 
```bash
gcc -Wall -Wextra exit_q3.c -o enseash
./enseash
```
 
### Tests
 
Typing `exit` ends the shell and returns to bash:
 
![Exit command test](screenshots/q3_exit.png)
 
Pressing Ctrl+D at the prompt has the same effect:
 
![Ctrl+D test](screenshots/q3_ctrl_d.png)
 
**Difficulty met:** in a first version, `== 0` was written inside the parentheses of `strncmp(...)`. The length passed was then `0`, so `strncmp` compared nothing and `exit` was never recognised. Moving the parenthesis fixed it.
 

## Question 4 — Exit status and signals

File: `status_q4.c`

We use `wait(&status)` to retrieve the child's termination status. `WIFEXITED()` and `WEXITSTATUS()` detect a normal exit and retrieve its code. `WIFSIGNALED()` and `WTERMSIG()` handle termination by a signal. We use `sprintf()` to format the prompt and `write()` to display it. `has_status` keeps the first prompt unchanged.

```bash
gcc -Wall status_q4.c -o enseash
./enseash
```

### Tests

First, we tested the exit code separately using `sprintf()` and `write()`.

![Exit code test](screenshots/q4_status_test.png)

Then, we integrated the code into the prompt: `true`, `ls` and `fortune` return 0, while `false` and an unknown command return 1.

![Prompt test](screenshots/q4_prompt_test.png)

We ran `cat` inside EnseaSH and used a second terminal to find its PID and send `SIGKILL` with `kill -SIGKILL 6843` (PID for this test).

![Sending SIGKILL](screenshots/q4_kill_test.png)

The shell displayed `[sign:9]` and returned to the prompt.

![Signal test](screenshots/q4_signal_test.png)

## Question 5 — Execution time

File: `execution_time_q5.c`

- **Measurement:** we call `clock_gettime(CLOCK_MONOTONIC, ...)` just before `fork()` and just after `wait()`. `wait()` only returns when the child has finished, so the interval covers the whole command. `CLOCK_MONOTONIC` never jumps backwards, unlike the system date.
- **Calculation:** each reading is a `struct timespec` with `tv_sec` (seconds) and `tv_nsec` (nanoseconds). `get_elapsed_ms()` converts the difference to milliseconds: seconds × `MS_PER_SECOND` (1000) + nanoseconds ÷ `NS_PER_MS` (1 000 000). Example: from 2.9 s to 3.1 s gives 1 × 1000 + (−800) = 200 ms.
- **Display:** `print_prompt()` shows the duration next to the status: `enseash [exit:0|10ms] %`.

```bash
gcc -Wall -Wextra execution_time_q5.c -o enseash
./enseash
```

### Tests

`date` takes a few milliseconds. We ran `cat`, waited a few seconds and pressed Ctrl+D: the prompt showed a duration matching the waiting time.

![Q5 — Execution time](screenshots/q5_execution_time.png)

## Question 6 — Commands with arguments

File: `arguments_q6.c`

We use `parse_arguments()` to split the input buffer at spaces and tabs. Each argument is referenced by a pointer in an array terminated by `NULL`. We replace `execlp()` with `execvp()` to execute commands with a variable number of arguments.

The execution time measurement from Question 5 is integrated into the prompt. The parent measures the elapsed time using `clock_gettime()` before `fork()` and after `wait()`.

```bash
gcc -Wall -Wextra arguments_q6.c -o enseash
./enseash
```

### Tests

The detailed file listing is displayed correctly, and the prompt shows a successful exit status and an execution time of 2 ms.

![Q6 — Detailed listing and execution time](screenshots/q6_listing_test.png)

The command `hostname -i` returns `127.0.1.1` in our WSL environment, confirming that the `-i` argument is passed correctly.

![Q6 — hostname with an argument](screenshots/q6_hostname_test.png)

## Question 7 — Redirections with `<` and `>`

File: `redirections_q7.c`

Every process has three file descriptors: `0` (stdin), `1` (stdout) and `2` (stderr). A command like `ls` writes to descriptor 1 without knowing where it leads. `apply_redirections()` is called in the child, just before `execvp()`, and for each `<` or `>`:

- **`open()`** opens the file and returns a new descriptor (e.g. 3). For `>`: `O_WRONLY | O_CREAT | O_TRUNC` (write, create if missing, empty if it exists) with permissions `rw-r--r--`. For `<`: `O_RDONLY`.
- **`dup2(fd, target)`** makes stdout (or stdin) point to the same file as `fd`.
- **`close(fd)`** removes the extra descriptor.
- **`args[i] = NULL`** cuts the argument list at the operator, so `execvp()` does not pass `>`, `<` or the file name to the command.

This is done in the child so that only the command is redirected; the shell keeps printing its prompt on the screen. Descriptors stay open across `exec`, so the new program starts already redirected.

```bash
gcc -Wall -Wextra redirections_q7.c -o enseash
./enseash
```

### Tests

`ls > filelist.txt` prints nothing because the output goes into the file. `cat filelist.txt` shows the list, and `wc -l < filelist.txt` counts its lines by reading the file instead of the keyboard.

![Q7 — Redirections](screenshots/q7_redirection_testfull.png)

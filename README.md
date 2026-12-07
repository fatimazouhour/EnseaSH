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
 

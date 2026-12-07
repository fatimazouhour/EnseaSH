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

# myshell

A Unix shell implementation written in C from scratch, supporting command execution, I/O redirection, piping, background processes, and custom built-ins.

## Features

- **Command execution** via `fork()` + `execvp()`
- **I/O redirection** — `>` (overwrite), `>>` (append), `<` (input)
- **Piping** — `cmd1 | cmd2`
- **Background execution** — `command &`
- **Zombie process reaping** — non-blocking cleanup via `waitpid(WNOHANG)`
- **Signal handling** — shell ignores `Ctrl+C` (`SIGINT`), unlike child processes
- **Built-in commands**:
  - `cd` — supports `cd`, `cd ~`, `cd -` (previous directory), `cd <path>`
  - `pwd`
  - `help`
  - `exit`
- **Status-aware colored prompt** — prompt turns green on success, red on failure of the last command

## Build

```bash
gcc myshell.c -o myshell
```

## Run

```bash
./myshell
```

## Example usage
mybash ls -l | grep .c

mybash echo hello > out.txt
mybash cat < out.txt
mybash sleep 5 &
mybash cd -


## What I learned

Building this taught me process management (`fork`, `exec`, `waitpid`), file descriptor manipulation (`dup2`), inter-process communication (`pipe`), and signal handling in a Unix environment — the core mechanics behind how real shells like `bash` work under the hood.

## Author

Salma

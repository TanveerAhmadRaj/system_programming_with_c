# tanveer-shell: My Own Mini Shell in C

A small Unix shell built from scratch to understand how a terminal runs commands.

## Features
- Prompt and command loop (`Ctrl+D` or `exit` to quit)
- Runs any program with arguments: `ls -l`, `echo hello`, `cat file.c`
- Built-in `cd` (with no argument → home folder) and `exit`
- Error messages (`command not found`, bad folder)
- Shows the exit code of failed commands: `[exit code: 127]`

## How it works
```
read line → split into words → built-in?  yes → run it in the shell itself
                                          no  → fork → child: execvp → parent: wait
```
- `cd` must be a built-in: a child process changing its own folder can't change the shell's folder.

## Structure
```
include/shell.h    declarations
src/main.c         the loop
src/input.c        read_line: prompt + fgets
src/parse.c        parse_line: strtok into args (NULL-terminated)
src/builtins.c     run_builtin: cd
src/exec.c         run_command: fork + execvp + wait, returns exit code
Makefile           make / make run / make clean (picks up every src/*.c)
```

## Build and run
```bash
make run
```

## Future ideas
Pipes (`ls | grep c`), redirection (`>`, `<`), quotes, background jobs (`&`), Ctrl+C handling, history.

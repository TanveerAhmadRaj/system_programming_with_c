# Phase 2, Lesson 03: Processes, fork, exec, wait + Mini Shell

## Program vs process
- **Program** = a file on disk (a recipe 📖). **Process** = a running program (cooking 🍳),
  with its own memory, stack, heap and file descriptors.
- Every process has a **PID**; its parent's is the **PPID**. Every run = a new process = a new PID.
- Programs I run from the terminal are children of bash (`echo $$` = bash's PID).

## fork: copy the process 🧬
```c
pid_t pid = fork();
```
- Called once, **returns twice**: in the parent it returns the child's PID, in the child it returns 0
  (-1 on error, and then no child exists).
- Both continue from the line after `fork()`. Use the return value to decide who does what
  (twins with different notes in their pockets 👯).
- No guaranteed order between parent and child.

## Orphans, zombies and wait
- Parent exited first → child is an **orphan** → another process adopts it
  (my child printed parent PID 20386 instead of the real one).
- Child exited but the parent hasn't waited → **zombie** 🧟 (record kept for the parent).
- `wait(NULL)` → the parent waits for the child and cleans its record.
  With wait, the child saw the real parent PID and the parent's last line always came last.

## exec: become another program 🦋
```c
char *args[] = { "ls", "-l", NULL };   // like argv, NULL at the end
execvp("ls", args);                    // v = array, p = search PATH
perror("execvp");                      // only runs if exec FAILED
```
- Replaces the process's code and memory; **the PID stays the same**.
- On success exec **never returns**.
- Mistake: `char args[]` (array of chars) instead of `char *args[]` (array of pointers to strings).

## bash = fork + exec + wait
```
bash → fork() → child: execvp("ls") → runs → exits
     → wait() → shows the next prompt
```

## Exit status
```c
int status;
wait(&status);
if (WIFEXITED(status))   code = WEXITSTATUS(status);      // normal exit
if (WIFSIGNALED(status)) sig  = WTERMSIG(status);         // killed (segfault = 11)
```
0 = success, non-zero = failure, 127 = command not found, 128 + signal = killed by a signal.

## Permissions in ls -l
`-rwxr-xr-x` = 0755 for programs (x = executable), `-rw-r--r--` = 0644 for source files, `d` = directory.

## Mini shell project (../project-mini-shell)
1. Loop: prompt (`fflush(stdout)` since there's no `\n`), `fgets` (NULL on Ctrl+D), strip `\n`
2. Run commands with fork + execvp + wait; the child must `exit(127)` if exec fails,
   otherwise the child continues the loop and there are two shells!
3. Parse with `strtok(line, " \t")` into a NULL-terminated `args` (`max_args - 1` to leave room for NULL).
   Bug I had: a missing space in `" \t"`, so lines were never split.
   Debug trick: print `[%s]` around each arg to see spaces.
4. `cd` built-in with `chdir()`; `cd` alone → `getenv("HOME")`.
   cd can't be a child: the child would change only its own folder, then die.
5. Exit codes: `ls gayab` → 2, `chai` → 127, `false` → 1.

Compiler caught: `run_command(line)` passing `char *` where `char **` was expected
(the header told the compiler the new type).

## My summary (in my own words)
- 

# (gray)sh

*Individual effort (25 pts)*

- :warning: Stanford's Measure of Software Similarity (MOSS) system will be used on this
assignment, per EECS Policy Letter #10. My intent in using this tool is as a
deterrent.
- :warning: This assignment is **not** eligible for grace days and the
standard EECS late policy applies.
- :warning: Generative AI is **not** allowed in any form on this assignment.
- :warning: Google is **not allowed**, you can use [DuckDuckGo NOAI](https://noai.duckduckgo.com/)

### Assumptions

* You have reviewed our
  [C coding guidelines](https://westpoint.instructure.com/courses/12414/pages/c-coding-guidelines)

### Artifacts

You must submit the following artifacts, via GitHub, no later than the due
 date specified on the course schedule:

* Source code [graysh.c](graysh.c) (_update the header!_)
* e-Acknowledgment, in [DAAW.md](DAAW.md) (must be the final commit)

Your source code will consist of a single C file, graysh.c which must compile
 without warnings or errors using:

```bash
gcc --std=c99 -Wall -Werror graysh.c -o graysh
```

### Instructions

The most fundamental interface between UNIX and normal users is the shell. When
 you log into EECS Linux, you are dropped into a shell. The shell allows users
 to type in commands to execute, and typically provide easy access to system
 facilities such as file redirection, pipes, exit codes, and so on. Examples
 include the (Ken) Thompson shell, Bourne shell, C shell, Bourne-again shell
 (BASH), and Zsh.

You will implement a shell which reads a space-delimited command line and
 executes the command with the given arguments. Your shell will also feature a
 background mode which a user can invoke by adding a trailing `&` to the end of
 their command. Unless the `&` is present, the shell should wait until the
 invoked command exits before it prompts for the next command. If the `&` is
 present, then the shell should immediately prompt for another command after
 executing one. Your shell requires a space between the last character of the
 command and the `&`.

You may use the `fork`, `execve`, `wait`, and `_exit` system calls and the
 `fgets`, `perror`, `sprintf`, and `fprintf` library calls as well as their
 related constant definitions. You can find documentation about each of these
 system calls in section two of the Linux man pages (e.g., `man 2 fork`).

As an example, `./graysh` should produce a prompt like:
```bash
$
```

You should be able to run a command both in the foreground:

```bash
$ ./graycat /etc/passwd
root:x:0:0:root:/root:/bin/bash
bin:x:1:1:bin:/bin:/sbin/nologin
daemon:x:2:2:daemon:/sbin:/sbin/nologin
. . .
$
```
and background (note that grayshell requires a space before the &):

```bash
$ /usr/bin/gedit &
$
```

### Implementation hints

**Error handling:** Each of the system calls (except `exit`) you use return a
 `-1` if they encounter an error and set an appropriate error number (aka
 `errno`). Your shell should write a message to `stderr` (i.e., file
 descriptor 2) if it encounters an error. When an error condition has occurred,
 the `perror` function will output a nice explanation of the error to `stderr`
 based on the `errno` that was set by the process that encountered the error.
 (There's no magic here...)

**Forking:** The `fork` system call makes a duplicate of the currently-running
 process which then runs in parallel with its parent. Fork will return one of
 three values:

1. `-1`, which indicates an error (nothing happened);
2. `0`, which indicates execution in the child process; or
3. `> 0`, which indicates execution in the parent process (the value is the process ID of the child).

**Exit code:** The `wait` system call can be tricky. It returns a `-1` if the
 wait operation itself encounters an error. Separately, it sets the value
 pointed to by its argument to a code which corresponds to the argument the
 child passed to `exit`.

**Shell Prompts:** Shell prompts are usually printed to _standard error_. Try
 running `bash -i 2> shelloutput` you should see the output of a program
 (e.g., `ls -al`) but you won't see the prompts of the commands that you typed!
 Check the contents of `shelloutput` after running a command.

## References

- man-pages [fork(2)](https://man7.org/linux/man-pages/man2/fork.2.html), or [Wikipedia](https://en.wikipedia.org/wiki/Fork_(system_call))
- man-pages [execve(2)](https://man7.org/linux/man-pages/man2/execve.2.html), or [Wikipedia](https://en.wikipedia.org/wiki/Exec_(system_call))
- man-pages [wait(2)](https://man7.org/linux/man-pages/man2/wait.2.html), or [Wikipedia](https://en.wikipedia.org/wiki/Wait_(system_call))
- man-pages [\_exit(2)](https://man7.org/linux/man-pages/man2/_exit.2.html)
- [DuckDuckGo](https://noai.duckduckgo.com/)

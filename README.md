\# Unix Shell in C



A lightweight POSIX-compliant Unix command-line shell implemented in C as part of the \*Systems Programming\* (\*Systemprogrammierung\*) course at TU Berlin.



\## Features



\* \*\*Process Execution:\*\* Spawns and manages child processes using `fork()`, `execvp()`, and `waitpid()` to execute standard system binaries.

\* \*\*Background Processes:\*\* Supports asynchronous command execution via the `\&` operator without blocking the interactive prompt.

\* \*\*Interactive Line Editing:\*\* Integrates `linenoise` (`util/linenoise`) for responsive terminal line editing and command history navigation.

\* \*\*Built-in Commands:\*\* Handles core shell built-ins (such as `cd` and `exit`) directly within the parent process.



\## Project Structure



```text

.

├── Makefile

├── shell.c

├── shell.h

└── util/

&#x20;   ├── linenoise.c

&#x20;   └── linenoise.h


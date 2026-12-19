# Minishell · Unix command interpreter

A team project in C that turns a command line into running processes. My contribution focused on execution, built-in commands, pipelines, redirections, signals and exit statuses. My teammate implemented parsing.

## Build and run on Linux

Install a C compiler, Make and GNU Readline development headers. On Debian or Ubuntu, the packages are `build-essential` and `libreadline-dev`.

```sh
make
./minishell
```

Try these commands at the shell prompt:

```sh
echo hello | wc -c
echo $?
pwd
exit
```

The pipeline should count six bytes, including the newline. The next command prints the previous exit status.

## How a command runs

1. [Parsing](parsing/) tokenizes the input, checks the grammar and builds a command list.
2. [Execution](execution/) sets up pipes and file descriptors for input, output, append and here-document redirections.
3. [Built-ins](builtin/) include `echo`, `cd`, `pwd`, `export`, `unset`, `env` and `exit`. A standalone `cd` must change the shell's own working directory.
4. The shell waits for child processes and records the status of the last command in a pipeline.

This project implements a subset of shell behavior. It is intended for interactive use with the features above.

Part of the 42 Network curriculum at 1337 Coding School.

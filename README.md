# C - Simple Shell

A simple UNIX command interpreter written in C
for the Holberton School software engineering program.

## Learning Objectives

- UNIX shell implementation
- Process creation using fork
- Command execution using execve
- Environment variables and PATH resolution
- Memory management
- Interactive and non-interactive modes

## Compilation

After implementing the shell:

    gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hsh

## Usage

Interactive mode:

    ./hsh

Non-interactive mode:

    echo "/bin/ls" | ./hsh

## Manual

    man ./man_1_simple_shell

## Authors

- Norah Aljaloud
- Suliman Alnuais

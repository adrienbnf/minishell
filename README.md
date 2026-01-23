# Minishell project

## Context

This project was carried out as part of my studies at **EPITECH**. If the commit are not from me it's just because it's my student's Github account.

## Project goals

Create a shell similar to [tcsh](https://fr.wikipedia.org/wiki/Tcsh) in C.

## Requirements

- **Linux system**
- **make**
- **gcc**

## Getting started

Clone the repository on your machine and build the executable via the project's Makefile:

```bash
git clone https://github.com/adrienbnf/minishell.git
cd minishell/
make 
```

Then you can launch the shell using:

```bash
./mysh
```

## Features

- Command launching using **PATH** evironment variable
- `env`, `setenv` and `unsentenv` builtins
- `cd` builtins
- `exit` builtins
- Redirections using `>`, `>>` and `|`
- Multiple commands launching using `;`
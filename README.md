# 🐚 Minishell

> *As beautiful as a shell.*

This project is a simple shell written in C. It is a core project in the 42/1337 curriculum designed to help understand how a shell works, delving into processes, file descriptors, signals, and abstract syntax trees (AST) or tokenization.

---

## 🚀 Overview

Minishell is a stripped-down version of `bash`. It reads user input, parses it, and executes the commands. It handles everything from basic command execution to complex pipelines, redirections, and environment variable expansions.

## ✨ Features

Our shell successfully implements the following features required by the subject:

* **Prompt:** Displays a prompt while waiting for a new command.
* **History:** Keeps a working history of entered commands using `readline`.
* **Executable Search:** Locates and launches the right executable based on the `PATH` environment variable, or by using absolute/relative paths.
* **Quotes Handling:**
  * Single quotes (`'`) prevent the shell from interpreting meta-characters in the quoted sequence.
  * Double quotes (`"`) prevent interpretation of meta-characters except for `$` (environment variables).
* **Redirections:**
  * `<` redirects input.
  * `>` redirects output.
  * `<<` (heredoc) reads input until a line containing the specified delimiter is seen.
  * `>>` redirects output in append mode.
* **Pipes (`|`):** Connects the output of one command to the input of the next.
* **Environment Variables:** Expands `$VARIABLE` to its value.
* **Exit Status:** Expands `$?` to the exit status of the most recently executed foreground pipeline.
* **Signals:** Handles `ctrl-C`, `ctrl-D`, and `ctrl-\` correctly, mimicking `bash` behavior.

## 🛠️ Built-in Commands

Minishell includes its own implementation of the following built-ins:

* `echo` (with the `-n` option)
* `cd` (with only a relative or absolute path)
* `pwd` (prints current working directory)
* `export` (exports environment variables)
* `unset` (unsets environment variables)
* `env` (prints the environment without arguments)
* `exit` (exits the shell with an optional status code)

## 🧰 Prerequisites & Compilation

To build and run this project, you need `gcc` or `clang`, `make`, and the `readline` library installed on your system.

### Compilation

Clone the repository and run `make` to compile the executable.

```bash
git clone <your_repository_url>
cd minishell
make
```

Available make commands:
```bash
    make - Compiles the minishell executable.

    make clean - Removes object files.

    make fclean - Removes object files and the executable.

    make re - Recompiles the entire project.
```

## 💻 Usage

Once compiled, run the executable to start the shell:
```bash
./minishell
```
You can now use it just like you would use bash!
```bash
minishell$ echo "Hello 1337!" | grep "Hello" > output.txt
minishell$ cat output.txt
Hello 1337!
minishell$ exit
```

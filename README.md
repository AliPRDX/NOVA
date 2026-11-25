<div align="center">

# NOVA

### A little shell, built from scratch.

**A custom Linux shell written in C++**

[![Language](https://img.shields.io/badge/Language-C%2B%2B-blue.svg)](https://en.cppreference.com/)
[![Platform](https://img.shields.io/badge/Platform-Linux-green.svg)](https://www.kernel.org/)
[![Version](https://img.shields.io/badge/Version-1.0-brightgreen.svg)]()

</div>

---

## About

NOVA is a small custom Linux shell written in C++.

## Features

- **Custom Terminal Interface** – A clean, colored prompt with username and current directory.
- **Command Execution** – Run external Linux programs using `fork()` and `execvp()`.
- **File Management** – Create, remove, and manage files and directories.
- **Command History** – Keep track of previously entered commands using GNU Readline.
- **Input & Output Redirection** – Supports `<`, `>` and `>>`.
- **System Information** – Display system details through the built-in `neofetch` command.
- **Process Management** – Create and manage child processes using `fork()`.
- **Built-in Commands** – A collection of useful commands for everyday terminal operations.

## Commands

| Command | Description |
|:---|:---|
| `help` | Display available commands |
| `clear` | Clear the terminal |
| `echo` | Print text |
| `pwd` | Show current directory |
| `cd` | Change directory |
| `ls` | List directory contents |
| `touch` | Create files |
| `mkdir` | Create directories |
| `rm` | Remove files |
| `rmdir` | Remove directories |
| `history` | Show command history |
| `fork` | Create a child process |
| `neofetch` | Display system information |
| `exit` | Exit NOVA |

NOVA also supports running external Linux commands.

## Installation

### Requirements

- Linux
- C++ compiler (G++)
- GNU Readline library

### Clone the repository

```bash
git clone https://github.com/AliPRDX/NOVA.git
cd NOVA
```

### Install dependencies

On Ubuntu / Debian:

```bash
sudo apt update
sudo apt install g++ libreadline-dev
```

### Compile

Assuming the source file is named `main.cpp`:

```bash
g++ main.cpp -o nova -std=c++17 -lreadline -pthread
```

### Run

```bash
./nova
```

## Redirection

NOVA supports basic input and output redirection.

```bash
echo Hello NOVA > output.txt
```

Append output to a file:

```bash
echo Hello again >> output.txt
```

Read input from a file:

```bash
cat < output.txt
```

## Built With

- **C++** – Main programming language.
- **Linux System Calls** – Process creation and file system operations.
- **GNU Readline** – Command input and history management.

---

<div align="center">

**NOVA v1.0**

Built with C++ on Linux.

*Learning by building.*

</div>

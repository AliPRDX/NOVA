<div align="center">

 _   _  ____  _   _   _
| \ | |/ __ \| \ | | / \
|  \| | |  | |  \| |/ _ \
| |\  | |__| | |\  / ___ \
|_| \_|\____/|_| \/_/   \_\

# NOVA

*A custom Linux shell written in C++*



!C++




!Platform




!License



</div>

---

## About

NOVA is a lightweight interactive shell built from scratch in C++ using low-level POSIX system calls (fork, execvp, pipe, dup2, waitpid). It features a Kali-style colored prompt, built-in file system commands, pipes, I/O redirection, and persistent command history powered by GNU Readline.

## Features

- 🎨 Colored two-line prompt showing user and current directory (with ~ shortening)
- 📁 Built-in file system commands with colored status messages
- 🔗 Pipes between two commands (cmd1 | cmd2)
- 📤 I/O redirection: >, >>, <
- 🕘 Persistent command history saved to ~/.NOVA_history
- ⌨️ Arrow-key history navigation and Tab completion via Readline
- 🖥️ neofetch-style system information display
- 🚀 Runs any external system command via execvp
- 🛡️ Ctrl+C stops the running command without closing the shell

## Built-in Commands

| Category | Command | Description |
|----------|---------|-------------|
| Basic | help | Show available commands |
| | clear | Clear the terminal screen |
| | echo | Display text |
| | pwd | Show current directory |
| | exit | Exit NOVA |
| File System | ls [path] | List directory contents (colored) |
| | cd [path] | Change directory (defaults to $HOME) |
| | touch | Create one or more files |
| | mkdir | Create one or more directories |
| | rm | Remove files |
| | rmdir | Remove empty directories |
| System | fork | Demonstrate creating a child process |
| | neofetch | Display system information |
| | history | Show command history |

## Requirements

- Linux
- g++ with C++17 support
- GNU Readline development library

On Debian / Ubuntu / Kali:

sudo apt install g++ libreadline-dev

On Fedora:

sudo dnf install gcc-c++ readline-devel

On Arch:

sudo pacman -S gcc readline

## Installation

git clone https://github.com/aliprdx/NOVA.git
cd NOVA
g++ -std=c++17 NOVA.cpp -o nova -lreadline
./nova

## Usage Examples

# Pipes
ls -l | grep .cpp

# Output redirection
date > today.txt
echo hello >> log.txt

# Input redirection
sort < names.txt

# Built-ins
mkdir projects
cd projects
touch main.cpp notes.txt
neofetch

## Keyboard Shortcuts

| Shortcut | Action |
|----------|--------|
| Ctrl+D | Exit NOVA |
| Ctrl+C | Stop the running command |
| ↑ / ↓ | Browse command history |
| Tab | Auto-complete file names |

## License

This project is licensed under the MIT License.

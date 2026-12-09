<div align="center">

# ⚡ NOVA

### A Custom Linux Shell Written in C++

<img src="https://img.shields.io/badge/Language-C++-blue?style=for-the-badge&logo=cplusplus&logoColor=white">
<img src="https://img.shields.io/badge/Platform-Linux-green?style=for-the-badge&logo=linux&logoColor=white">
<img src="https://img.shields.io/badge/Version-1.0-cyan?style=for-the-badge">
<img src="https://img.shields.io/badge/Status-Active-success?style=for-the-badge">

<br>

**A lightweight custom shell designed to explore Linux system programming.**

[Features](#-features) • [Commands](#-built-in-commands) • [Installation](#-installation) • [Usage](#-usage)

</div>

---

## 🖥️ About

**NOVA** is a custom Linux shell developed in C++ that provides an interactive command-line environment with built-in commands, external command execution, process management, and file system operations.

The project focuses on fundamental Linux system programming concepts, including process creation, system calls, inter-process communication, and command execution.

---

## ✨ Features

| Feature | Description |
|:---|:---|
| 🎨 Custom Interface | Colored terminal with a custom NOVA prompt |
| ⚙️ Command Execution | Execute external Linux commands |
| 🔀 Pipe Support | Connect two commands using pipes |
| 📂 File Management | Create, remove, and manage files and directories |
| 🔁 I/O Redirection | Input, output, and append redirection |
| 🧬 Process Management | Create child processes using `fork()` |
| 📜 Command History | Save and navigate command history |
| 🔍 System Information | Display system information using `neofetch` |
| ⌨️ Auto-completion | Tab-based filename completion |

---

## 📌 Built-in Commands

### Basic Commands

| Command | Description |
|:---|:---|
| `help` | Display available commands |
| `clear` | Clear terminal screen |
| `echo` | Display text |
| `pwd` | Show current directory |
| `exit` | Exit NOVA |

### File System Commands

| Command | Description |
|:---|:---|
| `ls` | List directory contents |
| `cd` | Change directory |
| `touch` | Create files |
| `mkdir` | Create directories |
| `rm` | Remove files |
| `rmdir` | Remove directories |

### System Commands

| Command | Description |
|:---|:---|
| `fork` | Create a child process |
| `neofetch` | Display system information |
| `history` | Show command history |

---

## 🔧 Shell Capabilities

### 1. External Command Execution

NOVA executes external Linux commands using `execvp()`.

```bash
whoami
uname -a
date
ps
```

### 2. Pipes

Connect the output of one command to the input of another.

```bash
ls | grep cpp
```

### 3. Input / Output Redirection

**Output Redirection**

```bash
ls > files.txt
```

**Append Output**

```bash
echo Hello >> output.txt
```

**Input Redirection**

```bash
sort < names.txt
```

### 4. Command History

NOVA automatically saves command history to:

```bash
~/.NOVA_history
```

Navigate through previous commands using the Up and Down arrow keys.

### 5. System Information

Run `neofetch` to display:

- Username
- Hostname
- Operating System
- Kernel Version
- Architecture
- Current Directory
- NOVA Version

---

## ⌨️ Keyboard Shortcuts

| Shortcut | Action |
|:---|:---|
| `Ctrl + C` | Interrupt running command |
| `Ctrl + D` | Exit NOVA |
| `Tab` | Filename auto-completion |
| `↑ / ↓` | Navigate command history |

---

## 🚀 Installation

### Requirements

- Linux Operating System
- G++ Compiler
- GNU Readline Library

### Install Dependencies

**Ubuntu / Debian**

```bash
sudo apt update
sudo apt install g++ libreadline-dev
```

### Clone Repository

```bash
git clone https://github.com/AliPRDX/NOVA.git
```

### Navigate to Project

```bash
cd NOVA
```

### Compile

```bash
g++ NOVA.cpp -o nova -lreadline
```

### Run

```bash
./nova
```

---

## 📁 Project Structure

```text
NOVA/
│
├── NOVA.cpp
│
└── README.md
```

---

## 🛠️ Technologies

- **C++** — Core programming language
- **POSIX API** — Linux system interfaces
- **GNU Readline** — Input handling and command history
- **Linux System Calls** — Process and file management
- **execvp()** — External command execution
- **fork()** — Process creation
- **pipe()** — Inter-process communication

---

<div align="center">

### ⚡ NOVA v1.0

**Built with C++ on Linux**

<br>

⭐ If you find this project interesting, consider giving it a star!

</div>

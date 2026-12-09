# NOVA

### Custom Linux Shell | C++

NOVA is a custom Linux shell developed in C++. It provides a command-line interface with built-in commands, external command execution, process management, file system operations, and essential shell features.

The project is designed to explore Linux system programming concepts such as process creation, inter-process communication, system calls, and command execution.

---

## Features

- **Custom Terminal Interface** – A colorful terminal with a custom NOVA welcome screen and prompt.
- **Built-in Commands** – Native commands for file and directory management.
- **External Command Execution** – Execute Linux commands using `execvp()`.
- **Process Management** – Create and manage child processes using `fork()`.
- **Pipe Support** – Connect two commands using `|`.
- **I/O Redirection** – Support for input and output redirection.
- **Command History** – Save and browse previously executed commands.
- **System Information** – Display system details with the `neofetch` command.
- **Command Autocompletion** – Use Tab to complete file names.
- **Colored Output** – Different colors for success, error, and information messages.

---

## Built-in Commands

| Command | Description |
|---|---|
| `help` | Display available commands |
| `clear` | Clear the terminal screen |
| `echo` | Display text |
| `pwd` | Show the current directory |
| `cd` | Change the current directory |
| `ls` | List directory contents |
| `touch` | Create files |
| `mkdir` | Create directories |
| `rm` | Remove files |
| `rmdir` | Remove directories |
| `fork` | Create a child process |
| `history` | Display command history |
| `neofetch` | Display system information |
| `exit` | Exit NOVA |

---

## Shell Features

### 1. External Command Execution

NOVA can execute external Linux commands using `execvp()`.

Examples:

```bash
whoami
uname -a
date
ps
```

### 2. Pipes

Connect the output of one command to the input of another using `|`.

```bash
ls | grep cpp
```

### 3. I/O Redirection

NOVA supports three types of I/O redirection:

**Output Redirection (`>`):**

```bash
ls > files.txt
```

**Append Output (`>>`):**

```bash
echo Hello >> output.txt
```

**Input Redirection (`<`):**

```bash
sort < names.txt
```

### 4. Command History

NOVA stores command history in:

```bash
~/.NOVA_history
```

Use the following shortcuts:

- `Up Arrow` – Previous command
- `Down Arrow` – Next command

### 5. System Information

Use `neofetch` to display information about your Linux system, including:

- Username
- Hostname
- Operating System
- Kernel Version
- Architecture
- Current Directory

---

## Keyboard Shortcuts

| Shortcut | Action |
|---|---|
| `Ctrl + C` | Stop the running command |
| `Ctrl + D` | Exit NOVA |
| `Tab` | Autocomplete file names |
| `Up / Down` | Navigate command history |

---

## Requirements

Before building NOVA, make sure you have:

- Linux Operating System
- C++ Compiler (G++)
- GNU Readline Library

### Install Dependencies

For Ubuntu / Debian:

```bash
sudo apt update
sudo apt install g++ libreadline-dev
```

---

## Installation

**1. Clone the repository:**

```bash
git clone https://github.com/AliPRDX/NOVA.git
```

**2. Navigate to the project directory:**

```bash
cd NOVA
```

**3. Compile the project:**

```bash
g++ NOVA.cpp -o nova -lreadline
```

**4. Run NOVA:**

```bash
./nova
```

---

## Project Structure

```text
NOVA/
│
├── NOVA.cpp
└── README.md
```

---

## Technologies Used

- **C++**
- **Linux System Calls**
- **POSIX API**
- **GNU Readline**
- **Linux Process Management**

---

## License

This project is open-source and available for educational and development purposes.

#include <iostream>
#include <unistd.h>
#include <cstdlib>
#include <sys/wait.h>
#include <string>
#include <sstream>
#include <vector>
#include <sys/utsname.h>
#include <pwd.h>
#include <fcntl.h>
#include <dirent.h>
#include <algorithm>
#include <sys/stat.h>
#include <stdio.h>
#include <thread>
#include <chrono>
#include <csignal>
#include <readline/readline.h>
#include <readline/history.h>
using namespace std;

// ==========================================
//              MESSAGE SYSTEM
// ==========================================

void success(string message)
{
    cout << "\033[1;32m[+] " << message << "\033[0m" << endl;
}

void error(string message)
{
    cout << "\033[1;31m[!] " << message << "\033[0m" << endl;
}

void info(string message)
{
    cout << "\033[1;36m[*] " << message << "\033[0m" << endl;
}

// ==========================================
//              LOADING ANIMATION
// ==========================================

void loading(string message)
{
    cout << "\033[1;36m[*] " << message << " ";

    for (int i = 0; i < 3; i++)
    {
        cout << ".";
        cout.flush();

        this_thread::sleep_for(chrono::milliseconds(1));
    }

    cout << "\033[0m" << endl;
}
// ==========================================
//              COMMAND EXECUTION
// ==========================================
void runCommand(vector<string> &cmd)
{
    vector<char *> argv;
    for (auto &a : cmd)
        argv.push_back((char *)a.c_str());
    argv.push_back(nullptr);

    execvp(argv[0], argv.data());
    cerr << "Command not found: " << argv[0] << endl;
    _exit(127);
}
// ==========================================
//              PIPE EXECUTION
// ==========================================
void runPipe(vector<string> &left, vector<string> &right)
{
    int fds[2];
    pipe(fds);

    pid_t p1 = fork();
    if (p1 == 0)
    {
        dup2(fds[1], 1);
        close(fds[0]);
        close(fds[1]);
        runCommand(left);
    }

    pid_t p2 = fork();
    if (p2 == 0)
    {
        dup2(fds[0], 0);
        close(fds[0]);
        close(fds[1]);
        runCommand(right);
    }

    close(fds[0]);
    close(fds[1]);
    waitpid(p1, nullptr, 0);
    waitpid(p2, nullptr, 0);
}
int main()
{

    signal(SIGINT, SIG_IGN);
    // ==========================================
    //              WELCOME SCREEN
    // ==========================================

    cout << "\033[1;36m";

    cout << "\n";
    cout << "  ╔══════════════════════════════════════════════╗\n";
    cout << "  ║                                              ║\n";

    cout << "\033[1;36m";
    cout << R"(  ║                                              ║
  ║          _   _  ____  _   _   _              ║ 
  ║         | \ | |/ __ \| \ | | / \             ║ 
  ║         |  \| | |  | |  \| |/ _ \            ║ 
  ║         | |\  | |__| | |\  / ___ \           ║ 
  ║         |_| \_|\____/|_| \/_/   \_\          ║ 
  ║                                              ║)";
    cout << "\033[0m";

    cout << "\n";

    cout << "\033[1;32m";
    cout << "  ║                NOVA v1.0                     ║\n";
    cout << "  ║                                              ║\n";
    cout << "\033[1;37m";
    cout << "  ║           Custom Linux Shell                 ║\n";

    cout << "\033[1;36m";
    cout << "  ║                                              ║\n";
    cout << "  ║       Type 'help' to see commands            ║\n";
    cout << "  ║                                              ║\n";
    cout << "  ╚══════════════════════════════════════════════╝\n";

    cout << "\033[0m\n";
    // ==========================================
    //              HISTORY INITIALIZATION
    // ==========================================
    const char *homeDir = getenv("HOME");
    string histFile = homeDir ? string(homeDir) + "/.NOVA_history"
                              : ".NOVA_history";

    read_history(histFile.c_str());
    while (true)
    {
        // ==========================================
        //              PROMPT INFORMATION
        // ==========================================
        char cwd[1024];
        string dir = "?";
        if (getcwd(cwd, sizeof(cwd)) != nullptr)
            dir = cwd;

        const char *home = getenv("HOME");
        if (home != nullptr)
        {
            string h = home;
            if (dir == h)
                dir = "~";
            else if (dir.rfind(h + "/", 0) == 0)
                dir = "~" + dir.substr(h.length());
        }
        string username = getpwuid(getuid())->pw_name;
        cout << "\033[1;32m┌──(\033[1;36m" << username << "㉿NOVA\033[1;32m)-[\033[1;37m"
             << dir << "\033[1;32m]\n";
        // ==========================================
        //              INPUT HANDLING
        // ==========================================
        cout << flush;

        char *input = readline("\001\033[1;32m\002└─$ \001\033[0m\002");

        if (input == nullptr) // Ctrl+D
        {
            cout << endl;
            break;
        }
        // ==========================================
        //              INPUT PROCESSING
        // ==========================================
        string line = input;
        free(input);

        if (!line.empty())
        {
            add_history(line.c_str());
            write_history(histFile.c_str());
        }
        istringstream iss(line);
        vector<string> args;
        string token;
        while (iss >> token)
            args.push_back(token);

        if (args.empty())
            continue;
        // ==========================================
        //              PIPE HANDLING
        // ==========================================
        auto it = find(args.begin(), args.end(), "|");
        if (it != args.end())
        {
            vector<string> left(args.begin(), it);
            vector<string> right(it + 1, args.end());

            if (left.empty() || right.empty())
                error("Syntax error near '|'");
            else
                runPipe(left, right);

            continue;
        }
        // ==========================================
        //              COMMAND SETUP
        // ==========================================
        string command = args[0];
        bool hasRedirect = find(args.begin(), args.end(), ">") != args.end() ||
                           find(args.begin(), args.end(), ">>") != args.end() ||
                           find(args.begin(), args.end(), "<") != args.end();
        // ==========================================
        //              fork
        // ==========================================
        if (command == "fork")
        {
            pid_t pid = fork();

            if (pid == 0)
            {
                cout << "Child Process | PID: " << getpid() << endl;
                _exit(0);
            }
            else if (pid > 0)
            {
                cout << "Parent Process | PID: " << getpid() << endl;
                cout << "Child PID: " << pid << endl;
                waitpid(pid, nullptr, 0);
            }
            else
            {
                error("Fork Failed!");
            }
        }
        // ==========================================
        //              pwd
        // ==========================================
        else if (command == "pwd" && !hasRedirect)
        {
            char cwd[1024];
            if (getcwd(cwd, sizeof(cwd)) != nullptr)
            {
                cout << cwd << endl;
            }
            else
            {
                perror("pwd");
            }
        }
        // ==========================================
        //              cd
        // ==========================================
        else if (command == "cd")
        {
            const char *path;

            if (args.size() < 2)
            {
                path = getenv("HOME");
            }
            else
            {
                path = args[1].c_str();
            }

            if (path == nullptr || chdir(path) != 0)
            {
                perror("cd");
            }
        }
        // ==========================================
        //              touch
        // ==========================================
        else if (command == "touch")
        {
            if (args.size() < 2)
            {
                cout << "usage: touch <filename>" << endl;
            }
            else
            {
                for (size_t i = 1; i < args.size(); i++)
                {
                    info("Creating file: " + args[i]);

                    loading("Creating file");

                    int fd = open(args[i].c_str(), O_WRONLY | O_CREAT, 0644);

                    if (fd < 0)
                    {
                        error("Failed to create file: " + args[i]);
                    }
                    else
                    {
                        close(fd);
                        success("File created: " + args[i]);
                    }
                }
            }
        }
        // ==========================================
        //             ls
        // ==========================================
        else if (command == "ls" && !hasRedirect)
        {
            const char *path = (args.size() > 1) ? args[1].c_str() : ".";

            DIR *dir = opendir(path);
            if (dir == nullptr)
            {
                perror(("ls: " + string(path)).c_str());
            }
            else
            {
                vector<string> names;
                struct dirent *entry;

                while ((entry = readdir(dir)) != nullptr)
                {
                    string name = entry->d_name;
                    if (name[0] != '.')
                        names.push_back(name);
                }
                closedir(dir);

                sort(names.begin(), names.end());
                for (auto &n : names)
                {
                    struct stat fileInfo;

                    if (stat((string(path) + "/" + n).c_str(), &fileInfo) == 0)
                    {
                        if (S_ISDIR(fileInfo.st_mode))
                            cout << "\033[1;34m";
                        else if (fileInfo.st_mode & S_IXUSR)
                            cout << "\033[1;32m";
                        else
                            cout << "\033[1;37m";
                    }

                    cout << n << "\033[0m  ";
                }

                cout << endl;
            }
        }
        // ==========================================
        //              mkdir
        // ==========================================
        else if (command == "mkdir")
        {
            if (args.size() < 2)
            {
                cout << "usage: mkdir <dirname>" << endl;
            }
            else
            {
                for (size_t i = 1; i < args.size(); i++)
                {
                    loading("Creating directory");

                    info("Creating directory: " + args[i]);

                    if (mkdir(args[i].c_str(), 0755) != 0)
                    {
                        error("Failed to create directory: " + args[i]);
                    }
                    else
                    {
                        success("Directory created: " + args[i]);
                    }
                }
            }
        }
        // ==========================================
        //              rm
        // ==========================================
        else if (command == "rm")
        {
            if (args.size() < 2)
            {
                cout << "usage: rm <filename>" << endl;
            }
            else
            {
                for (size_t i = 1; i < args.size(); i++)
                {
                    if (unlink(args[i].c_str()) != 0)
                    {
                        error("Failed to remove file: " + args[i]);
                    }
                    else
                    {
                        success("File removed: " + args[i]);
                    }
                }
            }
        }
        // ==========================================
        //              rmdir
        // ==========================================
        else if (command == "rmdir")
        {
            if (args.size() < 2)
            {
                cout << "usage: rmdir <dirname>" << endl;
            }
            else
            {
                for (size_t i = 1; i < args.size(); i++)
                {
                    if (rmdir(args[i].c_str()) != 0)
                    {
                        error("Failed to remove directory: " + args[i]);
                    }
                    else
                    {
                        success("Directory removed: " + args[i]);
                    }
                }
            }
        }
        // ==========================================
        //              clear
        // ==========================================
        else if (command == "clear")
        {
            system("clear");
        }
        // ==========================================
        //              echo
        // ==========================================
        else if (command == "echo" && !hasRedirect)
        {
            for (size_t i = 1; i < args.size(); i++)
            {
                if (i > 1)
                    cout << " ";
                cout << args[i];
            }
            cout << endl;
        }
        // ==========================================
        //              history
        // ==========================================
        else if (command == "history")
        {
            HIST_ENTRY **entries = history_list();

            if (entries)
            {
                for (int i = 0; entries[i] != nullptr; i++)
                {
                    cout << " " << i + 1 << "  "
                         << entries[i]->line << endl;
                }
            }
        }
        // ==========================================
        //              help
        // ==========================================
        else if (command == "help")
        {
            cout << "\n";

            cout << "\033[1;36m";
            cout << "  ╔══════════════════════════════════════════════╗\n";
            cout << "  ║                 N   O   V   A                ║\n";
            cout << "  ║                  HELP CENTER                 ║\n";
            cout << "  ╠══════════════════════════════════════════════╣\n";
            cout << "\033[0m";

            cout << "\033[1;33m";
            cout << "  BASIC COMMANDS\n";
            cout << "\033[0m";

            cout << "  \033[1;32mhelp      \033[0m Show available commands\n";
            cout << "  \033[1;32mclear     \033[0m Clear terminal screen\n";
            cout << "  \033[1;32mecho      \033[0m Display text\n";
            cout << "  \033[1;32mpwd       \033[0m Show current directory\n";
            cout << "  \033[1;32mexit      \033[0m Exit NOVA\n";

            cout << "\n\033[1;33m";
            cout << "  FILE SYSTEM COMMANDS\n";
            cout << "\033[0m";

            cout << "  \033[1;32mls        \033[0m List directory contents\n";
            cout << "  \033[1;32mcd        \033[0m Change directory\n";
            cout << "  \033[1;32mtouch     \033[0m Create files\n";
            cout << "  \033[1;32mmkdir     \033[0m Create directories\n";
            cout << "  \033[1;32mrm        \033[0m Remove files\n";
            cout << "  \033[1;32mrmdir     \033[0m Remove directories\n";

            cout << "\n\033[1;33m";
            cout << "  SYSTEM COMMANDS\n";
            cout << "\033[0m";

            cout << "  \033[1;32mfork      \033[0m Create a child process\n";
            cout << "  \033[1;32mneofetch  \033[0m Display system information\n";
            cout << "  \033[1;32mhistory   \033[0m Show command history\n";
            cout << "\n\033[1;33m";
            cout << "  SHELL FEATURES\n";
            cout << "\033[0m";

            cout << "  \033[1;32mPipes     \033[0m Connect commands using | \n";
            cout << "  \033[1;32m>         \033[0m Redirect output to a file\n";
            cout << "  \033[1;32m>>        \033[0m Append output to a file\n";
            cout << "  \033[1;32m<         \033[0m Read input from a file\n";
            cout << "  \033[1;32mExternal  \033[0m Execute system commands\n";
            cout << "\n\033[1;33m";
            cout << "  KEYBOARD SHORTCUTS\n";
            cout << "\033[0m";

            cout << "  \033[1;32mCtrl+D    \033[0m Exit NOVA\n";
            cout << "  \033[1;32mCtrl+C    \033[0m Stop running command (NOVA stays open)\n";
            cout << "  \033[1;32mUp/Down   \033[0m Browse command history\n";
            cout << "  \033[1;32mTab       \033[0m Auto-complete file names\n";

            cout << "\n\033[1;33m";
            cout << "  NOTES\n";
            cout << "\033[0m";

            cout << "  \033[1;32m*         \033[0m History is saved in ~/.NOVA_history\n";
            cout << "\033[1;36m";
            cout << "\n  ╠══════════════════════════════════════════════╣\n";
            cout << "  ║                 NOVA v1.0 - C++              ║\n";
            cout << "  ╚══════════════════════════════════════════════╝\n";
            cout << "\033[0m";

            cout << endl;
        }
        // ==========================================
        //              neofetch
        // ==========================================
        else if (command == "neofetch")
        {
            struct utsname sysInfo;

            if (uname(&sysInfo) != 0)
            {
                perror("uname");
                continue;
            }

            struct passwd *pw = getpwuid(getuid());

            char cwd[1024] = "Unknown";

            if (getcwd(cwd, sizeof(cwd)) == nullptr)
                snprintf(cwd, sizeof(cwd), "Unknown");

            cout << "\n";

            // NOVA LOGO
            cout << "\033[1;36m";
            cout << R"(
             _   _  ____  _   _   _
            | \ | |/ __ \| \ | | / \
            |  \| | |  | |  \| |/ _ \
            | |\  | |__| | |\  / ___ \
            |_| \_|\____/|_| \/_/   \_\
            )";
            cout << "\033[0m";

            cout << "\033[1;32m";
            cout << "       NOVA v1.0\n";
            cout << "\033[0m\n";

            // SYSTEM INFORMATION
            cout << "\033[1;36m";
            cout << "    ╭──────────────────────────────────────╮\n";
            cout << "    │          " << username << " @ NOVA              │\n";
            cout << "    ├──────────────────────────────────────┤\n";
            cout << "\033[0m";

            cout << "\033[1;32m";
            cout << "    │ User      : \033[0m" << (pw ? pw->pw_name : "Unknown") << "\n";
            cout << "\033[1;32m";
            cout << "    │ Hostname  : \033[0m" << sysInfo.nodename << "\n";
            cout << "\033[1;32m";
            cout << "    │ OS        : \033[0m" << sysInfo.sysname << "\n";
            cout << "\033[1;32m";
            cout << "    │ Kernel    : \033[0m" << sysInfo.release << "\n";
            cout << "\033[1;32m";
            cout << "    │ Arch      : \033[0m" << sysInfo.machine << "\n";
            cout << "\033[1;32m";
            cout << "    │ Shell     : \033[0mNOVA\n";
            cout << "\033[1;32m";
            cout << "    │ Language  : \033[0mC++\n";
            cout << "\033[1;32m";
            cout << "    │ Directory : \033[0m" << cwd << "\n";

            cout << "\033[1;36m";
            cout << "    ╰──────────────────────────────────────╯\n";
            cout << "\033[0m";

            cout << "\n";
        }
        // ==========================================
        //              exit
        // ==========================================
        else if (command == "exit")
        {
            break;
        }
        // ==========================================
        //         EXTERNAL COMMAND EXECUTION
        // ==========================================
        else
        {
            pid_t pid = fork();

            if (pid == 0)
            {
                signal(SIGINT, SIG_DFL);

                vector<string> cleanArgs;

                for (size_t i = 0; i < args.size(); i++)
                {
                    string op = args[i];
                    // ==========================================
                    //               I/O REDIRECTION
                    // ==========================================
                    if (op == ">" || op == ">>" || op == "<")
                    {

                        if (i + 1 >= args.size())
                        {
                            cerr << "Missing file after " << op << endl;
                            _exit(1);
                        }

                        string file = args[i + 1];
                        int fd;
                        int target;

                        if (op == ">")
                        {
                            fd = open(file.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0644);
                            target = 1;
                        }
                        else if (op == ">>")
                        {
                            fd = open(file.c_str(), O_WRONLY | O_CREAT | O_APPEND, 0644);
                            target = 1;
                        }
                        else
                        {
                            fd = open(file.c_str(), O_RDONLY);
                            target = 0;
                        }

                        if (fd < 0)
                        {
                            perror(file.c_str());
                            _exit(1);
                        }

                        dup2(fd, target);
                        close(fd);

                        i++;
                    }
                    else
                    {
                        cleanArgs.push_back(args[i]);
                    }
                }

                if (cleanArgs.empty())
                    _exit(0);

                vector<char *> argv;
                for (auto &a : cleanArgs)
                    argv.push_back((char *)a.c_str());
                argv.push_back(nullptr);

                execvp(argv[0], argv.data());

                cerr << "Command not found: " << argv[0] << endl;
                _exit(127);
            }
            else if (pid > 0)
            {
                waitpid(pid, nullptr, 0);
            }
            else
            {
                error("Fork Failed!");
            }
        }
    }
    return 0;
}
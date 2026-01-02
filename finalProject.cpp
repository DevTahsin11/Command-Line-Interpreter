// Tahsin Ahmed 
// Final OS Project: Command Line Interpreter
// December 13, 2025

#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <cstdlib>
#include <unistd.h>
#include <sys/wait.h> 
using namespace std;

// Function To Split/Parse A Command
vector<string> splitCommand(const string& command)
{
    vector<string> tokens;
    string token;
    stringstream ss(command);
    
    while (ss >> token)
    {
        tokens.push_back(token);
    }
    
    return tokens;
} 

// Function To Operate Command "cd"
int cd_command(const vector<string>& tokens)
{
    const char* path = nullptr;

    if (tokens.size() > 1)
    {
        path = tokens[1].c_str();
    }
    else
    {
        path = getenv("HOME");
        if (path == nullptr)
        {
            cerr << "Error: HOME environment variable not set." << endl;
            return 1;
        }
    }
    
    if (chdir(path) == -1)
    {
        perror("chdir");
        return 1;
    }
    return 0;
} 

// Function To Operate "pwd"
int pwd_command()
{
    char* cwd = getcwd(nullptr, 0);
    if (cwd == nullptr)
    {
        perror("getcwd");
        return 1;
    }
    
    cout << "Current Directory: ";
    cout << cwd << endl;
    free(cwd);
    return 0;
} 

// Function To Keep Track of History of Commands
void addToHistory(const string& command, vector<string>& history)
{
    history.push_back(command);
    if (history.size() > 10)
    {
        history.erase(history.begin());
    }
}  

// Function To Operate "history"
int history_command(const vector<string>& history)
{
    for (size_t i = 0;i < history.size();i++)
    {
        cout << (i + 1) << " " << history[i] << endl;
    }
    return 0;
}  

// Function That Checks The Built-In Commands Prompted By User
bool builtInCommand(const string& command)
{
    return (command == "cd" || command == "pwd" || command == "history");
}

// Function To Handle Different Built-In Commands Properly
int builtInCommandHandler(const string& command, const vector<string>& tokens, const vector<string>& history)
{
    if (command == "cd")
    {
        return cd_command(tokens);
    }
    else if (command == "pwd")
    {
        return pwd_command();
    }
    else if (command == "history")
    {
        return history_command(history);
    }
    return 1;
}

int main() 
{
    vector<string> history; // Command History
    
    do {
        cout << "shell> "; // Asks For User Input
        cout.flush();
        string command; // Command Input
       
        // Ctrl+D Pressed, Exit Shell
        if (!getline(cin, command)) 
        {
            cout << endl;
            break;
        }
        if (command == "exit") break;

        if (command.empty()) continue;

        // Add Command To The History Buffer
        addToHistory(command, history);

        // Parses Tokens in Command
        vector<string> tokens = splitCommand(command);
        if (tokens.empty()) continue;

        // Finds Correct Output Based on User Input (Built-In Commands)
        if (builtInCommand(tokens[0]))
        {
            builtInCommandHandler(tokens[0], tokens, history);
            continue;
        }

        // Prepare For External Command Execution
        string executable = tokens[0];
        vector<string> args(tokens.begin() + 1, tokens.end());

        // Create A Child Process For Command Execution
        pid_t pid = fork();
        if (pid == -1)
        {
            perror("fork");
        }
        else if (pid == 0)
        {
            vector<char*> argvExec;
            argvExec.push_back(const_cast<char*>(executable.c_str()));

        for (auto &s:args) 
        {
            argvExec.push_back(const_cast<char*>(s.c_str()));
        }
            argvExec.push_back(nullptr);

            execvp(argvExec[0], argvExec.data());           
            perror("execvp");
            exit(EXIT_FAILURE);
        }
        else
        {
            // In The Parent Process: Wait For Child Process
            waitpid(pid, NULL, 0);
        }

    } while (true);

    return 0;
}
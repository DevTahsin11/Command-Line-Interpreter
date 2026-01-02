Tahsin Ahmed
CISC 3985: Operating Systems
Final Project: Command Line Interpreter

Project Overview:

This project is a UNIX-like command line interpreter that has been written in C++. It includes a shell that provides a interactive prompt, executes external programs by using UNIX system calls, and is able to parse user input in order to comprehend the inputted command. It is important to note that this shell is designed to only run on a Linux system. In further detail, the parent process executes the built-in commands while the child process executes the external commands with the use of fork().



Features Implemented:
- Interactive shell prompt
- Command parsing & argument handling
- External Programs gets executed using fork(), execvp(), and waitpid()
- Built-in commands: 
    - cd
    - pwd 
    - history 
    - exit
- External Programs available on Linux can get executed using execvp()
- Command history (stores up to a list of 10 previously used commands)
- Proper handling of a end of file input (Ctrl+D)


Build Instructions:

This project can be simply compiled using g++. Here is the command line I used to compile this project.

g++ -Wall -Wextra -g finalProject.cpp -o myshell


Running the Shell:

After compiling the file, you can run the file with this.

./finalProject

After running, the shell enters a loop of where it displays a prompt, waits for user input, processes and parses the input, and returns to the prompt.
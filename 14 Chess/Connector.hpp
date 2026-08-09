#ifndef CONNECTOR_H
#define CONNECTOR_H

#include <string>
#include <cstring>
#include <unistd.h>
#include <sys/wait.h>

static pid_t enginePid = -1;
static int pipeToEngine[2];   // parent writes[1] -> child stdin[0]
static int pipeFromEngine[2]; // child stdout[1] -> parent reads[0]

void ConnectToEngine(const char* path)
{
    pipe(pipeToEngine);
    pipe(pipeFromEngine);

    enginePid = fork();
    if (enginePid == 0)
    {
        dup2(pipeToEngine[0], STDIN_FILENO);
        dup2(pipeFromEngine[1], STDOUT_FILENO);
        dup2(pipeFromEngine[1], STDERR_FILENO);

        close(pipeToEngine[0]);  close(pipeToEngine[1]);
        close(pipeFromEngine[0]); close(pipeFromEngine[1]);

        execlp(path, path, (char*)nullptr);
        _exit(1); // execlp failed
    }

    close(pipeToEngine[0]);
    close(pipeFromEngine[1]);
}

std::string getNextMove(std::string position)
{
    std::string str;
    position = "position startpos moves " + position + "\ngo\n";

    write(pipeToEngine[1], position.c_str(), position.length());

    char buffer[2048];
    while (str.find("bestmove") == std::string::npos)
    {
        ssize_t read_ = read(pipeFromEngine[0], buffer, sizeof(buffer) - 1); // blocks until engine writes
        if (read_ <= 0) break;
        buffer[read_] = 0;
        str += buffer;
    }

    size_t n = str.find("bestmove");
    if (n != std::string::npos) return str.substr(n + 9, 4);

    return "error";
}

void CloseConnection()
{
    const char* quit = "quit\n";
    write(pipeToEngine[1], quit, strlen(quit));
    close(pipeToEngine[1]);
    close(pipeFromEngine[0]);
    if (enginePid > 0) waitpid(enginePid, nullptr, 0);
}

#endif // CONNECTOR_H

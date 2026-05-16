#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <cstdio>
#include <unistd.h>
#include <sys/wait.h>

int processCommand(const std::vector<std::string> &words);

int main()
{
    std::string line;

    while (true)
    {
        std::cout << "toy-shell> ";
        std::cout.flush();

        if (!std::getline(std::cin, line))
        {
            std::cout << '\n';
            break;
        }

        std::istringstream iss(line);
        std::vector<std::string> words;
        std::string word;

        while (iss >> word)
        {
            words.push_back(word);
        }

        if (words.empty())
        {
            continue;
        }

        if (line == "exit")
        {
            break;
        }

        const int result = processCommand(words);
        if (result != 0)
        {
            std::cerr << "exit status: " << result << '\n';
        }
    }

    return 0;
}

int processCommand(const std::vector<std::string> &words)
{
    if (words.empty())
    {
        return 0;
    }

    std::vector<char *> argv;
    argv.reserve(words.size() + 1);
    for (const auto &w : words)
    {
        argv.push_back(const_cast<char *>(w.c_str()));
    }
    argv.push_back(nullptr);

    const pid_t pid = fork();
    if (pid == -1)
    {
        std::perror("fork");
        return 1;
    }

    if (pid == 0)
    {
        execvp(argv[0], argv.data());
        std::perror("execvp");
        _exit(127);
    }

    int status = 0;
    if (waitpid(pid, &status, 0) < 0)
    {
        std::perror("waitpid");
        return 1;
    }

    if (WIFEXITED(status))
    {
        return WEXITSTATUS(status);
    }

    if (WIFSIGNALED(status))
    {
        return 128 + WTERMSIG(status);
    }

    return 1;
}

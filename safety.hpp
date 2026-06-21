#pragma once

#include <string>
#include <vector>
#include <stdexcept>
#include <system_error>
#include <cerrno>

#include <spawn.h>
#include <sys/wait.h>
#include <unistd.h>

extern char** environ;

// Run a program WITHOUT a shell. Each argument is passed literally to the
// target binary, so shell metacharacters ( ; && | ` $() newlines > < * ... )
// have no special meaning and cannot inject or chain extra commands.
//
//   args[0] = program to run (found via PATH, like execvp)
//   args[1..] = its arguments, one vector element per argument
//
// Returns the child's exit code. Throws on spawn/wait failure.
inline int run_no_shell(const std::vector<std::string>& args) {
    if (args.empty()) {
        throw std::invalid_argument("run_no_shell: no program specified");
    }

    // Build a null-terminated argv. posix_spawnp doesn't modify the
    // strings; the C API just wants non-const char*, hence the cast.
    std::vector<char*> argv;
    argv.reserve(args.size() + 1);
    for (const std::string& a : args) {
        argv.push_back(const_cast<char*>(a.c_str()));
    }
    argv.push_back(nullptr);

    pid_t pid = 0;
    int rc = posix_spawnp(&pid, argv[0], nullptr, nullptr,
                          argv.data(), environ);
    if (rc != 0) {
        throw std::system_error(rc, std::generic_category(),
                                "posix_spawnp failed");
    }

    int status = 0;
    while (waitpid(pid, &status, 0) == -1) {
        if (errno != EINTR) {
            throw std::system_error(errno, std::generic_category(),
                                    "waitpid failed");
        }
    }

    if (WIFEXITED(status))   return WEXITSTATUS(status);
    if (WIFSIGNALED(status)) return 128 + WTERMSIG(status);
    return -1;
}
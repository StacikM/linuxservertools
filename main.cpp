#include <iostream>
#include "cli.hpp"
#include <unistd.h>
#include "helpers.hpp"
#include <filesystem>

using namespace std;

int main(int argc, char** argv) {
    if (Helpers::IsBanned(geteuid())) {
        cout << "You are forbidden to use this program as stated by your system admin. Please consult your system administrator for more information.";
        return 0;
    }
    //remember kids index 0 is the command
    string cmd = "";
    if (argc > 1 && argv[1] != nullptr) {
        cmd = argv[1];
    }
    string additional = "";
    if (argc > 2 && argv[2] != nullptr) {
        additional = argv[2];
    }

    std::filesystem::path exePath = std::filesystem::read_symlink("/proc/self/exe");
    Helpers::programName = exePath.string();

    if (argc == 1) {
        cout << "Linux Server Tools\nBy CTK\n\nPlease use --help for all commands";
        return 0;
    }

//    string bypassRootProtection = "";
//    if (argc > 3 && argv[3] != nullptr) {
//        bypassRootProtection = argv[3];
//    }

//    if (geteuid() == 0 && bypassRootProtection != "--pls-root" && cmd != "addToPath") {
//        cout << "No root, please! Using root can break some commands,\nif you REALLY REALLY want root, add --pls-root as the final argument (you need to add -- before it if your command has no second argument)";
//        exit(1);
//    }
//commented out because its kinda useless

    runCLI(cmd, additional);
}
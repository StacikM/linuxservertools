#include <iostream>
#include <cstdlib>
#include <string>
#include <fstream>
#include <vector>
#include <unistd.h>
#include <algorithm>
#pragma once

class Helpers {
public:
    static inline std::string programName = "";
    static inline std::string banFile = "banned_users.txt";

    static bool ufw_installed() {
        return system("command -v ufw >/dev/null 2>&1") == 0;
    }

    static std::string TheOneBehindItAll() {
        const char* conn = std::getenv("SSH_CONNECTION");

        if (!conn) {
            return "Not an SSH session";
        }

        std::string s(conn);
        return s.substr(0, s.find(' '));
    }

    static bool AmIRoot() {
        return geteuid() == 0;
    }

    static void IncorrectCommand() {
        std::cout << "Incorrect command, please use --help for all commands";
        std::exit(127); // 127 = command not found
    }

    // ban system
    static std::vector<uid_t> LoadBannedUsers() {
        std::vector<uid_t> users;
        std::ifstream file(banFile);

        if (!file.is_open()) return users;

        uid_t id;
        while (file >> id) {
            users.push_back(id);
        }

        return users;
    }

    static void SaveBannedUsers(const std::vector<uid_t>& users) {
        std::ofstream file(banFile, std::ios::trunc);
        if (!file.is_open()) return;

        for (auto id : users) {
            file << id << "\n";
        }
    }

    static bool IsBanned(uid_t id) {
        auto users = LoadBannedUsers();
        return std::find(users.begin(), users.end(), id) != users.end();
    }

    static void BanUser(uid_t id) {
        auto users = LoadBannedUsers();

        if (std::find(users.begin(), users.end(), id) == users.end()) {
            users.push_back(id);
            SaveBannedUsers(users);
        }
    }

    static void UnbanUser(uid_t id) {
        auto users = LoadBannedUsers();

        users.erase(
            std::remove(users.begin(), users.end(), id),
            users.end()
        );

        SaveBannedUsers(users);
    }
};
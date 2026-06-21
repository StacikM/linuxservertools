#include <iostream>
#include "server.hpp"
#include "helpers.hpp"
#include <filesystem>
#include "safety.hpp"

using namespace std;

void listCmds() {
    cout << "Linux Server Tools \n\nAll Commands\n\n";
    cout << "--help - List cmds" << endl;
    cout << "--pls-root - Bypass the root check" << endl;
    cout << "banIp - Ban IP using firewall (SUDO)" << endl;
    cout << "unbanIp - Unban IP (SUDO)" << endl;
    cout << "firewall - Manage firewall" << endl;
    cout << "internetStatus - Find out if you have internet" << endl;
    cout << "sessions - Logged in people" << endl;
    cout << "kickSession - Forcefully end a user session (SUDO)" << endl;
    cout << "listeningPorts - Shows all listening ports (SUDO)" << endl;
    cout << "addToPath - Add this program to PATH (SUDO)" << endl;
    cout << "g-announce - Do a global announcement accross the system (SUDO)" << endl;
    cout << "banUser - Forbid an userID from using this tool (SUDO)" << endl;
    cout << "unbanUser - Unforbid an userID from using this tool (SUDO)" << endl;
}

void banIp(const string iptoBan) {
    if (!Helpers::ufw_installed()) {
        cout << "Unfortunately, you don't have UFW installed on your system. Please install it" << endl;
        return;
    }
    if (iptoBan == Helpers::TheOneBehindItAll()) {
        cout << "Why are you trying to ban yourself??" << endl;
    }
    if (iptoBan == "") {
        cout << "Usage: banIp <ip>";
        return; 
    }

    run_no_shell({"sudo", "ufw", "deny", "from", iptoBan});
    cout << "IP " + iptoBan + " has been successfully permamently banned from use on your machine";
}

void unbanIp(const string iptoUnban) {
    if (iptoUnban == "") {
        cout << "Usage: unbanIp <ip>";
        return; 
    }

    if (!Helpers::ufw_installed()) {
        cout << "Unfortunately, you don't have UFW installed on your system. Please install it" << endl;
        return;
    }
    // no "is it this ssh conn" cuz like why would you ever try to unban yourself if your not banned

    run_no_shell({"sudo", "ufw", "delete", "deny", "from", iptoUnban});
    cout << "Removed rule that banned IP " + iptoUnban + " (if it ever existed)";
}

void internetStatus() {
    if (Helpers::TheOneBehindItAll() != "Not an SSH session") {
        cout << "You are literally connected using SSH.. yes you have internet";
        //no return because there are so many ways to ssh that i am sure someone can ssh in without internet and then make a youtube video of "How this linux tool is lying to you"
    }

    int result = run_no_shell({"ping", "-c", "1", "google.com"});

    if (result == 0) {
        cout << "You are connected to the internet";
    } else {
        cout << "You are not connected to the internet or you just stumbed on a rare case where google is down";
    }
}

void sessions() {
    run_no_shell({"w"});
    //i feel ashamed of myself but welp
}

void kickSession(const string sessionId) {
    std::string cmd = "sudo loginctl terminate-session " + sessionId;
    cout << "You will be asked your password to kick out the user" << endl;
    run_no_shell({"sudo", "loginctl", "terminate-session", sessionId});
    cout << "Attempted to kick user";
}

void listenedToPorts() { // i have no idea how tired i was making this func name
    cout << "You will get asked for sudo priveleges" << endl;
    run_no_shell({"sudo", "lsof", "-i", "-P", "-n", "-sTCP:LISTEN"});
}

void addToPath() {
    if (!Helpers::AmIRoot()) {
        std::cout << "Run this command as root please";
        return;
    }
    std::filesystem::path src = Helpers::programName;
    std::filesystem::path dst = "/usr/local/bin/linuxservertools";
    try {
        std::filesystem::copy_file(
            src,
            dst,
            std::filesystem::copy_options::overwrite_existing
        );

        std::cout << "Success! You may now access the tool from everywhere\n";
    }
    catch (const std::filesystem::filesystem_error& e) {
        std::cout << "Copy failed: " << e.what() << "\n";
    }
}

void gannounce(const string m) {
    if (m == "") {
        cout << "Usage: g-announce <message>";
        return;
    }
    cout << "You will be asked for sudo";
    run_no_shell({"sudo", "wall", m});
    //no cout cuz the user will see it
}

void banUser(const int who) {
    if (!Helpers::AmIRoot()) {
        cout << "Please run this using root";
        return;
    }
    if (who == 0) {
        cout << "You may not ban root";
        return;
    }
    if (who == -1) {
        cout << "Usage: ban <userid>";
        return;
    }
    if (Helpers::IsBanned(who)) {
        cout << "Already banned";
        return;
    }

    Helpers::BanUser(who);
    cout << "Banned userID " << who;
}

void unbanUser(const int who) {
    if (!Helpers::AmIRoot()) {
        cout << "Please run this using root";
        return;
    }
    if (who == -1) {
        cout << "Usage: unban <userid>";
        return;
    }
    if (!Helpers::IsBanned(who)) {
        cout << "Already unbanned";
        return;
    }

    Helpers::UnbanUser(who);
    cout << "Unbanned userID " << who;
}

void firewall() {
    if (!Helpers::ufw_installed()) {
        cout << "Please install ufw";
        return;
    }
    cout << "Select an option:\n1 - Status\n2 - Enable a port\n3 - Disable a port\n4 - Apply changes and Enable Firewall\n5 - Disable firewall?\n\nYou will be repetitivly asked sudo for every command\nSelect An Option: ";
    string theChoice;
    cin >> theChoice;
    if (theChoice == "1") {
        run_no_shell({"sudo", "ufw", "status"});
        run_no_shell({"sudo","ufw","status","numbered"});
    } else if (theChoice == "2") {
        string port;
        string idk;
        cout << "\nEnter a port: ";
        cin >> port;
        cout << "Enter tcp or udp";
        cin >> idk;
        if (idk != "tcp" && idk != "udp") {
            cout << "You have made an error in your choice. Please try again and type in lowercase";
            return;
        }
        std::string rule = port + "/" + idk; // e.g. "80/tcp"
        run_no_shell({"sudo", "ufw", "allow", rule});
        cout << "Would you like to apply the new changes?\nY/N (default Y):";
        string newCHanges;
        cin >> newCHanges;
        if (newCHanges == "y" || newCHanges == "Y") run_no_shell({"sudo", "ufw", "enable"});
        else if (newCHanges == "n" || newCHanges == "N") cout << "Changes not applied. If you want to apply them, run 'sufo ufw enable' in a terminal";
        else run_no_shell({"sudo", "ufw", "enable"});
    } else if (theChoice == "3") {
        string port;
        string idk;
        cout << "\nEnter a port: ";
        cin >> port;
        cout << "Enter tcp or udp";
        cin >> idk;
        if (idk != "tcp" && idk != "udp") {
            cout << "You have made an error in your choice. Please try again and type in lowercase";
            return;
        }
        if (port == "22" && Helpers::TheOneBehindItAll() != "Not an SSH session") {
            cout << "WARNING! You are behind a SSH session and you have tried to block the ssh port. ARE YOU SURE you want to block the ssh port? This tool is not responsible for any additional maintenance after warning you. Y/N (default N): ";
            string uSure;
            cin >> uSure;
            if (uSure == "y" || uSure == "Y") {
                std::string rule = port + "/" + idk;            // e.g. "443/tcp"
                int result = run_no_shell({"sudo", "ufw", "deny", rule});
                if (result != 0) {
                    std::cerr << "ufw deny failed (exit " << result << ")\n";
                }
                cout << "Would you like to apply the new changes?\nY/N (default Y):";
                string newCHanges;
                cin >> newCHanges;
                if (newCHanges == "y" || newCHanges == "Y") run_no_shell({"sudo", "ufw", "enable"});
                else if (newCHanges == "n" || newCHanges == "N") cout << "Changes not applied. If you want to apply them, run 'sufo ufw enable' in a terminal";
                else run_no_shell({"sudo", "ufw", "enable"}); 
                } else if (uSure == "n" || uSure == "N") {
                    cout << "Cancelled";
                    exit(0);
                } else {
                    cout << "Cancelled";
                    exit(0);
            }
        }

        std::string rule = port + "/" + idk;            // e.g. "443/tcp"
        int result = run_no_shell({"sudo", "ufw", "deny", rule});
        if (result != 0) {
            std::cerr << "ufw deny failed (exit " << result << ")\n";
        }
        cout << "Would you like to apply the new changes?\nY/N (default Y):";
        string newCHanges;
        cin >> newCHanges;
        if (newCHanges == "y" || newCHanges == "Y") run_no_shell({"sudo", "ufw", "enable"});
        else if (newCHanges == "n" || newCHanges == "N") cout << "Changes not applied. If you want to apply them, run 'sufo ufw enable' in a terminal";
        else run_no_shell({"sudo", "ufw", "enable"}); 
    } else if (theChoice == "4") {
        cout << "You will be asked for sudo" << endl;
        run_no_shell({"sudo", "ufw", "enable"});
        cout << "Enabled firewall";
    }
}
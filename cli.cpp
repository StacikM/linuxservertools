#include <string>
#include "server.hpp"
#include "helpers.hpp"

void runCLI(const std::string& cmd, const std::string& additional) {
    if (cmd == "--help") listCmds();
    else if (cmd == "banIp") banIp(additional);
    else if (cmd == "unbanIp") unbanIp(additional);
    else if (cmd == "internetStatus") internetStatus();
    else if (cmd == "sessions") sessions();
    else if (cmd == "kickSession") kickSession(additional);
    else if (cmd == "listeningPorts") listenedToPorts();
    else if (cmd == "addToPath") addToPath();
    else if (cmd == "g-announce") gannounce(additional);
    else if (cmd == "banUser") banUser(std::stoi(additional));
    else if (cmd == "unbanUser") unbanUser(std::stoi(additional));
    else if (cmd == "firewall") firewall();
    else Helpers::IncorrectCommand();
}
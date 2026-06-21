#pragma once
#include <string>

void listCmds();
void banIp(const std::string iptoBan);
void unbanIp(const std::string iptoUnban);
void internetStatus();
void sessions();
void kickSession(const std::string idkatthispoint);
void listenedToPorts();
void addToPath();
void gannounce(const std::string m);
void firewall();
void banUser(const int who = -1);
void unbanUser(const int who = -1);
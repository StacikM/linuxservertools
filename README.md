# Linux Server Tools

###### A tool by CTK

A simple C++ command-line tool for servers, built to make life easier for sysadmins and SSH users. It wraps common server-management tasks (firewall control, session management, announcements, and more) behind short, memorable commands.

> Sorry for the source code not having many comments but it should be fairly obvious what each part is doing.

---

## Features

- **Firewall control** - view status, open/close ports, and enable/disable UFW
- **IP banning** - block or unblock individual IPs at the firewall level
- **Session management** - see who's logged in and kick users off
- **Global announcements** - broadcast a message to every logged-in user
- **Port visibility** - list all listening ports on the machine
- **Access control** - ban or unban specific user IDs from using the tool
- **Connectivity check** - quickly find out if the machine has internet

---

## Requirements

- A C++ compiler with C++17 support (for `std::filesystem`)
- [**UFW**](https://help.ubuntu.com/community/UFW) (Uncomplicated Firewall) — required for all firewall and IP-ban features
- **sudo** privileges — many commands need elevated permissions (marked **SUDO** below)
- A Linux system with standard utilities available: `w`, `ping`, `lsof`, `wall`, `loginctl`

---

## Building

```bash
./build.sh
```

Then run it:

```bash
./linuxservertools --help
```

To make it available system-wide, run the `addToPath` command **as root**, it will copy the binary to `/usr/local/bin/linuxservertools` so you can call it from anywhere.

---

## Commands

| Command | Description | Needs sudo |
|---|---|:---:|
| `--help` | List all available commands | |
| `--pls-root` | Bypass the root check | |
| `banIp <ip>` | Ban an IP using the firewall | ✅ |
| `unbanIp <ip>` | Remove a ban rule for an IP | ✅ |
| `firewall` | Interactive firewall menu (status, open/close ports, enable/disable) | ✅ |
| `internetStatus` | Check whether the machine has internet | |
| `sessions` | Show currently logged-in users | |
| `kickSession <id>` | Forcefully end a user session | ✅ |
| `listeningPorts` | Show all listening ports | ✅ |
| `addToPath` | Add this program to PATH | ✅ |
| `g-announce <message>` | Broadcast a message to all users | ✅ |
| `banUser <userid>` | Forbid a user ID from using this tool | ✅ |
| `unbanUser <userid>` | Allow a previously banned user ID | ✅ |

---

## Usage Examples

Ban an IP:

```bash
linuxservertools banIp 203.0.113.42
```

Announce something to everyone logged in:

```bash
linuxservertools g-announce "Server reboot in 10 minutes!"
```

Manage the firewall interactively:

```bash
linuxservertools firewall
```

---

## Notes & Warnings

- **SSH users:** the firewall menu will warn you before blocking port `22`, but be careful — blocking the SSH port can lock you out of your own machine. The tool is not responsible for recovery if you do this anyway.
- You **cannot** ban root (user ID `0`).
- You'll be prompted for your sudo password on commands that require elevated privileges.
- `internetStatus` assumes you have internet if you're connected over SSH (since, well, you clearly do).

---

## License

Copyright 2026
Stanislas MARKOV
Apache 2.0 in LICENSE file
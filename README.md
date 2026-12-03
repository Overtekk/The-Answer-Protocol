*This project has been created as part of the 42 curriculum by npillet, nbuchy, roandrie*

<p align="center">
  <img src="assets/tap.png" width="260" />
</p>
<h3 align="center">
  <em>A shared-world retro text adventure</em>
</h3>

---

<div align="center">
  <img src="https://img.shields.io/badge/SCORE-None-%235CB338?style=for-the-badge&logo=42&logoColor=white"/>
  <img src="https://img.shields.io/badge/COMPLETED-No-%23007ACC?style=for-the-badge&logo=calendar&logoColor=white"/>
</div>

## ⚠️ Disclaimer

- **Full Portfolio:** This repository focuses on this specific project. You can find my entire 42 curriculum 👉 [here (roandrie)](https://github.com/Overtekk/42).
- **Subject Rules:** I strictly follow the rules regarding 42 subjects; I cannot share the PDFs, but I explain the concepts in this README.
- **Archive State:** The code is preserved exactly as it was during evaluation (graded state). I do not update it, so you can see my progress and mistakes from that time.
- **Academic Integrity:** I encourage you to try the project yourself first. Use this repo only as a reference, not for copy-pasting. Be patient, you will succeed.
- **Group Project:** This project was made by a group of 3 students, you can find our github by clicking our name [npillet](https://github.com/noemiepi), [nbuchy](https://github.com/buchy16), [roandrie](https://github.com/Overtekk)

---

## ✏️ Quick Start

```bash

```

---

## 📂 Description
The goal of this project is to create our own small, persistent-feeling world where multiple players can explore rooms, chat, and cooperate in real time. </br>
The server will speak simple, line-based TCP protocol, and the two clients (one command-line and graphical) will bring that world to life.

### 📜 Summary:
The group must deliver:
- A **Server** implementing the complete command set required in RFC 42TAP
- A **CLI Client** for text-based interaction
- A **GUI Client** for a richer interface
- Static **world data** (YAML or JSON) for rooms, items, and NPCs
- A **building tool** appropriate for the chosen language with targets/commands

### 📝 Rules:
- Must be written in **C, C++, Rust, Go or Zig**
- Must strictly adhere to **RFC 42TAP** specifications
- Server must handle disconnects gracefully and remove the player state before broadcasting leave events.
- Both clients (CLI and GUI) must remain responsive while receiving asynchronous events

### 📮 Makefile:
This project building tool is a Makefile. Here are the rules:
- Main rules:
  - **server**: Build the server
  - **cli_client**: Build the CLI client
  - **gui_client**: Build the GUI client
  - **run_server**: Run the server
  - **run_cli**: Run the CLI client
  - **run_gui**: Run the GUI client

- Development rules:
  - **devserv**: Build and run the server 
  - **devcli**: Build and run the CLI client
  - **devgui**: Build and run the GUI client

- Clean-up rules:
  - **clean**: Remove object files and GUI build directory
  - **fclean**: Also remove generated binaries
  - **re**: Rebuild from scratch

- Other:
  - **git_absolute**: Build command

---

## Instructions
### 💡 Building and Running
#### Server
``` bash
make server

make run_server
```
or 
``` bash
make devserv
```

The server loads the world data. If the file isn't valid, the program returns an error message and stops.

#### CLI client
In a second terminal, type this:
``` bash
make cli_client

make run_cli
```
or 
``` bash
make devcli
```

Game commands can now be typed, but first, you need to connect:
``` bash
CONNECT [player_name]
```

#### GUI client
``` bash
make gui_client

make run_gui
```
or 
``` bash
make devgui
```

---

## ⚙️ Architecture
*section explaining your server design choices (dispatcher/router vs inline handling, concurrency model, etc.)*

## 📡 Protocol Implementation
TAP operates over TCP connections using UTF-8 encoded, line-oriented messages terminated by a single newline character. The protocol defines the server response as follows:
- `OK` for successful replies
- `ERR` for warnings, invalid usage
- `EVT` for game events such as chat, group, room presence, item use

### Implemented Commands
- **Core**: `CONNECT`, `LOOK`, `MOVE`, `QUIT`, `HELP`
- **Communication**: `CHAT GLOBAL`, `CHAT ROOM`, `CHAT GROUP`, `WHO`
- **Group Management**: `GROUP CREATE`, `GROUP INVITE`, `GROUP JOIN`, `GROUP LEAVE`
- **Resource Interaction**: `TAKE`, `DROP`, `INVENTORY`, `TALK`, `EQUIP`, `ITEM_INFO`
- **Combat System**: `ATTACK`, `ACT`, `ITEM`, `SPARE`, `STATUS`, `FLEE`
- **Quest System**: `QUEST`, `QUESTS`
- **Shop System**: `ITEMS`, `ITEM_INFO`, `INVENTORY`, `BUY`, `QUIT`
- **Username Logging**: `CHANGE`, `KEEP`, `DELETE`, `QUIT`

### Implemented Events
- **Room**: `PRESENCE ENTER`, `PRESENCE LEAVE`, `TAKE ITEM`, `DROP ITEM`, `CHAT`
- **Global**: `CHAT`
- **Group**: `INVITE`, `JOIN`, `LEAVE`, `CHAT`
- **Stats**: `PLAYERS`

### Deviations from RFC 42TAP
#### Extra Commands
- A `HELP` command can be used by the player at any state of the game to obtain the possible commands
- The combat system has other commands than `ATTACK` and `STATUS`. There is `ACT`, `ITEM`, `SPARE`, `FLEE`
- Some items can be equipped using `EQUIP`, and by using the command `ITEM_INFO` the item information will be displayed to the player.
- There is a functional shop in game and therefore needs a few commands to work properly, such as: `ITEMS`, `ITEM_INFO`, `INVENTORY`, `BUY` and `QUIT`

#### Extra Events
Two additional room events were implemented:
- `TAKE ITEM`: Inform players in the same room which item was taken by whom
- `DROP ITEM`: Inform players in the same room which item was dropped, with the item type, by whom

## 🗡 Combat System
*section describing your turn-based combat mechanics, damage formulas, initiative order, and additional combat commands (DEFEND, FLEE, etc.)*

## 📰 Quest System
*section explaining your quest progression mechanics, completion validation, and reward systems*

## 🌍 World Design
*section describing your world layout, room connections, NPC roles, and item distribution*

## 🔌 Server Logging
The server's logs are displayed in the standard output and standard error. The logs are also written in a file.

**Log Format**
``` bash
 [LOG] [EVENT_TYPE] [dd/mm/YYYY-HH:MM:SS.mmm]: message
```

**Event Types**:
- `INFO` (INFO, grey, stdout)
- `WARN` (WARN, yellow, stderr)
- `ERROR` (ERROR, red, stderr)

*output destinations, and how to monitor server behavior and detect abuse patterns*

## 🫂 Group Contributions
The task realized during this project for each member is listed below:
- [**roandrie | Overtekk**](https://github.com/Overtekk)
  - Server
  - CLI Client
  - World Design
  -

- [**nbuchy | buchy16**](https://github.com/buchy16)
  - GUI Client
  - World Design
  -

- [**npillet | noemiepi**](https://github.com/noemiepi)
  - Server
  - CLI Client
  - README
  -

## 🔨 Testing
There are no automatic tests for the following sections.

### Multiplayer Functionality
1. After building it, start the server with `./tap_server`
2. Open at least two terminals and, after building it, start the client with `./tap_cli_client` in each terminal
3. Connect with unique names using the command `CONNECT`
4. Test general commands such as, `WHO`, `CHAT GLOBAL` or `CHAT ROOM`.
5. Test `EVT`, here `ROOM PRESENCE` and `ITEM` events are more interesting. By moving in and out of rooms or either taking or dropping items, one player can see what the other is up to.
6. Test group commands such as, `GROUP CREATE`, `GROUP INVITE`, `GROUP JOIN`, `CHAT GROUP` and `GROUP LEAVE`

### Combat System
1. Connect and go to a room with a hostile NPC
2. Use `LOOK` to have the NPC's name
3. Start the combat with `ATTACK [NPC_name]`
*todo*

### Quest Mechanics
*todo*

---

## 📚 Resources

### C++
| Resource | Description |
| :------: | :---------: |
| [w3schools - Learning C++](https://www.w3schools.com/cpp/cpp_strings_access.asp) | Learning the base of C++ language |
| [learncpp - Learn C++](https://www.learncpp.com/) | Learning the base of C++ language |
| [trove assistants epita - CMake](https://trove.assistants.epita.fr/docs/cmake/) | How to use and create CMake |
| [geeksforgeeks - Virtual Base Class](https://www.geeksforgeeks.org/cpp/virtual-base-class-in-c/) | Introduction and explanations about Virtual Base Class |

### Libraries
| Resource | Description |
| :------: | :---------: |
| [raylib github](https://github.com/raysan5/raylib) | Official repo of the `raylib` library |
| [yaml-cpp github](https://github.com/jbeder/yaml-cpp) | Official repo of the `yaml` library |
| [json github](https://github.com/nlohmann/json) | Official repo of the `json` library |

### Assets
Deltarune assets are created by Toby Fox and Temmie. They were gathered on [The Spriters Resource](https://www.spriters-resource.com/pc_computer/deltarune/asset/110448/).

### AI was used to:
- **As a teacher**: help understand notions that we don't understand, helping with the architecture and parts of the code. Everything is verified by us and understood. AI did not do this project. It was only used like a supervisor to see if things worked and if things were valid.
- **To be more efficient**: instead of writing boring code or the same code (e.g. `convert enum to str`), AI was asked to write this for us with clear instructions, then inspected. Helping us to speed up the process.
- **As a code-checker**: check if some part of the code is valid and if it's the best methods. Since we are learning C++, we didn't know the best approch.

---

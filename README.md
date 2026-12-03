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
The project is built with a **Makefile**, which calls CMake. See [Makefile](#-makefile) for all the rules.

**You need:** Linux, a C++17 compiler, `make`, `cmake` 3.16+, `git`, the [raylib dependencies](https://github.com/raysan5/raylib/wiki/Working-on-GNU-Linux), and a GitHub SSH key (used to download `hoxml`).

Run all the commands **from the root of the repository**. The libraries are downloaded on the first build.

| Component | Build | Run |
| :-------- | :---- | :-- |
| Server | `make server` | `./tap_server` |
| CLI client | `make cli_client` | `./tap_cli_client [ip]` |
| GUI client | `make gui_client` | `./tap_gui_client [ip]` |

**How to play:**
1. Start the server. It loads `data/world_data.yaml` and listens on port `8080`.
2. In another terminal, start a client. Without an IP, it connects to your own machine (`127.0.0.1`).
3. In the CLI client, type `connect <username>`, then `help` to list the [commands](#️-commands). The GUI client connects by itself, as `Nomi`.
4. To stop the server, type `stop` in its console.

---

## ⚙️ Architecture
*section explaining your server design choices (dispatcher/router vs inline handling, concurrency model, etc.)*

## 📡 Protocol Implementation
This section lists every difference between our server and RFC 42TAP.

### Error codes
Errors are sent as `ERR <code> <NAME> : <description>`. The RFC defines `ERR <code> <message>`: we keep the code and name, and add a readable description so a CLI player understands the problem without knowing the code.

All the RFC codes are defined with their original number and name. The RFC does not cover many failure cases of our gameplay, so we added the following codes:

| Code | Name | Meaning |
| :--: | :--- | :------ |
| 127 | COMMAND_NOT_FOUND | Unknown command (same meaning as the shell exit status) |
| 202 | INVALID_USERNAME | Username is not 3 to 20 characters long |
| 203 | MISSING_USERNAME | `CONNECT` without a username |
| 204 | MISSING_NPC | Command sent without its NPC argument |
| 205 | MISSING_ITEM | Command sent without its item argument |
| 404 | PLAYER_NOT_FOUND | Player not found |
| 404 | ROOM_NOT_FOUND | Room not found |
| 404 | QUEST_NOT_FOUND | Quest not found |
| 405 | ENTITY_SPARED | The enemy was spared and cannot be attacked again |
| 405 | NPC_NOT_SHOP | NPC is not a shop |
| 407 | NPC_NO_DIALOGUE | NPC has nothing to say |
| 408 | NPC_NOT_IN_ROOM | NPC exists but is in another room |
| 408 | ITEM_NOT_IN_ROOM | Item is not in the player's room |
| 409 | ITEM_NOT_WEAPON | `EQUIP` on an item which is not a weapon |
| 500 | NOT_IN_COMBAT | Combat command outside a combat |
| 501 | NOT_YOURN_TURN | Command sent during the enemy turn |
| 502 | ALREADY_IN_COMBAT | The enemy is already fighting another player |
| 600 | NO_MONEY | Not enough money |
| 900 | CONNEXION ERROR | Disconnected from the server (shares the code of `CONNECTION_FAILED`) |
| 904 | SYSTEM_ERROR | The server cannot start because of a system error |

### Connection
- On a new connection, the server sends `Use "connect [USERNAME]" to launch the game` to the client.
- Players are saved when they leave. Connecting with a saved username opens an extra step where the player answers `KEEP`, `DELETE` or `CHANGE <username>`, so a progression is never lost or overwritten by accident.

### Message format
- Replies end with an empty line (`\n\n`) to separate them visually in the CLI.
- Some messages are sent without the `OK` / `ERR` prefix (welcome message, saved username question, failed `KEEP` / `DELETE`).

### Events
- Formats are more descriptive than in the RFC, for example `EVT ROOM PRESENCE ENTER: player <name> entered <room>`.
- `EVT STATS players=<n>` counts the players of the room, not of the whole server.
- Added events: `EVT TAKE ITEM` and `EVT DROP ITEM`, so players of a room see the items change.


## ⌨️ Commands
Commands are case-insensitive. The available commands depend on the current state of the player.

### Before joining the game
| Command | Description |
| :------ | :---------- |
| `CONNECT <username>` | Join the game (3 to 20 characters) |
| `HELP [command]` | List the commands or explain one |
| `QUIT` | Leave the server |

### Saved username
Shown when connecting with the username of a saved player.

| Command | Description |
| :------ | :---------- |
| `KEEP` | Resume the saved progression |
| `DELETE` | Erase the saved progression and start again |
| `CHANGE <username>` | Connect with another username |
| `HELP [command]` | List the commands or explain one |
| `QUIT` | Leave the server |

### Exploration
| Command | Description |
| :------ | :---------- |
| `LOOK [--details]` | Describe the current room (`--details` used by GUI client) |
| `MOVE <north\|south\|east\|west>` | Move to an adjacent room |
| `WHO` | List the connected players |
| `TAKE <item id>` | Pick up an item |
| `DROP <item id>` | Drop an item |
| `INVENTORY [--details]` | Show your items, equipped weapon and money |
| `EQUIP <item id>` | Equip a weapon |
| `ITEM_INFO <item id>` | Describe an item |
| `TALK <npc id>` | Talk to an NPC, or open its shop |
| `ATTACK <npc id>` | Start a combat |
| `QUEST <quest id>` | Describe one of your quests |
| `QUESTS` | List your quests |
| `STATUS` | **TODO** (only works during a combat) |
| `CHAT <scope> <message>` | **TODO** |
| `GROUP_CREATE` | **TODO** |
| `GROUP_INVITE <username>` | **TODO** |
| `GROUP_JOIN` | **TODO** |
| `GROUP_LEAVE` | **TODO** |
| `HELP [command]` | List the commands or explain one |
| `QUIT` | Leave the game |

### Combat
| Command | Description |
| :------ | :---------- |
| `ATTACK` | Attack the enemy |
| `ACT [action]` | List the actions or perform one |
| `ITEM [item id]` | List your consumables or use one |
| `SPARE` | Spare the enemy if possible |
| `FLEE` | Try to run away |
| `STATUS` | Show the health of both fighters |
| `HELP [command]` | List the commands or explain one |

### Shop
| Command | Description |
| :------ | :---------- |
| `ITEMS` | List the items for sale and your money |
| `BUY <item>` | Buy an item |
| `ITEM_INFO <item id>` | Describe an item |
| `INVENTORY [--details]` | Show your inventory |
| `HELP [command]` | List the commands or explain one |
| `QUIT` | Leave the shop |

### Server console
| Command | Description |
| :------ | :---------- |
| `kill <username>` | Kill a player |
| `stop` / `quit` | Stop the server |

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

- [**nbuchy | buchy16**](https://github.com/buchy16)
  - GUI Client

- [**npillet | noemiepi**](https://github.com/noemiepi)
  - CLI Client (Connection through the CLI)
  - Events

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

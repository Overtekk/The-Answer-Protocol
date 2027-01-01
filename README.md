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
# Clone the repository
git clone https://github.com/Overtekk/The-Answer-Protocol.git
cd The-Answer-Protocol

# Download the libraries and build the server and both clients
make

# Terminal 1: start the server
make run_server

# Terminal 2: start the CLI client, then type: connect <username>
make run_cli

# Or start the GUI client
make run_gui
```

You need a GitHub SSH key to download one of the libraries. See [Building and Running](#-building-and-running) for the full requirements.

---


## 📂 Description
The goal of this project is to create our own small, persistent-feeling world where multiple players can explore rooms, chat, and cooperate in real time. </br>
The server speaks a simple, line-based TCP protocol, and two clients (one command-line and one graphical) bring that world to life.

### 📜 Summary:
The group must deliver:
- A **server** implementing the complete command set of the RFC 42TAP
- A **CLI client** for text-based interaction
- A **GUI client** (toolkit of our choice) for a richer interface
- Static **world data** (YAML or JSON) for rooms, items, and NPCs
- A **building tool** appropriate for the chosen language, with targets to install the dependencies, compile, run, lint, and clean

### 📝 Rules:
- Must be written in **C, C++, Rust, Go or Zig** (Python is forbidden)
- Networking and GUI libraries are allowed
- Communication uses TCP sockets, UTF-8, and one message per line (`\n` terminated)
- Must strictly adhere to the **RFC 42TAP** specifications (syntax, error codes, message formats), and every deviation must be documented
- The code must follow the standard linting practices of the language
- The server must handle disconnects gracefully and remove the player state before broadcasting leave events
- Both clients (CLI and GUI) must remain responsive while receiving asynchronous events
- No persistence is required: the state may reset when the server restarts

### 📮 Makefile:
The building tool of this project is a Makefile. Running `make` without a rule is the same as `make all`.

- **Main rules:**
  - `all`: Build the server and both clients
  - `server`: Build the server
  - `cli_client`: Build the CLI client
  - `gui_client`: Build the GUI client

- **Run rules** (the binary must already be built):
  - `run_server`: Run the server
  - `run_cli`: Run the CLI client
  - `run_gui`: Run the GUI client

- **Development rules:**
  - `devserv`: Build and run the server
  - `devcli`: Build and run the CLI client
  - `devgui`: Build and run the GUI client

- **Clean-up rules:**
  - `clean`: Remove the compiled files (object files and binaries), but keep the CMake configuration
  - `fclean`: Run `clean`, then remove the `build` directory and the binaries
  - `re`: Run `fclean`, then `all`

- **Other:**
  - `git_absolute`: Download the missing libraries (Git submodules). The build rules `all`, `server`, `cli_client` and `gui_client` run it automatically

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
3. In the CLI client, type `connect <username>`, then `help` to list the [commands](#️-commands). ##TODO GUI
4. To stop the server, type `stop` in its console.

---

## ⚙️ Architecture

### Overview
```text
CLI client ─┐                ┌─ CommandHandler ── GasterManager ─┬─ WorldState (rooms, entities, items, players)
            ├─ TCP ─ TCPServer                                  ├─ QuestManager
GUI client ─┘                └─ TCPEvent (EVT messages)         ├─ DialogueManager
                                                                ├─ CombatManager
                                                                └─ ShopManager
```

| Part | Role |
| :--- | :--- |
| `TCPServer` | Network loop: accepts clients, reads and writes the sockets, reads the server console |
| `TCPSession` | One per client: state, username, input and output buffers |
| `CommandHandler` | Parses a line, calls the game logic and builds the `OK` / `ERR` reply |
| `GasterManager` | Orchestrator of the game: owns the world and the other managers |
| `TCPEvent` | Sends the `EVT` messages to the concerned players |

The network code and the game logic are separated: the managers only know player names, never sockets.

### Startup
The server loads `data/world_data.yaml`, validates it, then builds the world before opening the port. Invalid world data stops the server with an error, so a broken world is never played.

### Concurrency model
The server runs on a **single thread** with `poll()` and **non-blocking sockets**.
- The same loop watches the listening socket, every client and the server console.
- Incoming data is buffered per client and handled only when a full line (`\n` terminated) has arrived.
- Replies are stored in an output buffer and sent when the socket is ready, so a slow client does not block the others.
- `poll()` waits at most 100 ms, so enemy turns keep progressing even when no client sends anything. Combat messages are delayed with timestamps, never with a sleep.

**Why:** the world is shared by all players. With one thread, two commands can never modify it at the same time (no mutex, no race condition), and `poll()` is enough for the number of players of this game.

### Command dispatch
We use a **dispatcher based on the state of the client**: `CommandHandler` first chooses a handler, which then switches on the command.

| Client state | Accepted commands |
| :----------- | :---------------- |
| Connected, not in game | Handshake (`CONNECT`...) |
| Saved username found | `KEEP`, `DELETE`, `CHANGE` |
| Exploring | Game commands |
| In a combat | Combat commands |
| In a shop | Shop commands |

**Why:** a command which makes no sense in the current state (such as `MOVE` during a fight) is refused in one place, instead of being checked inside every command.

### Clients
- **CLI client:** we chose to send the user input **directly** to the server, using the RFC syntax (only the surrounding spaces are removed). It uses `poll()` on both the keyboard and the socket, so events are displayed while the user is typing.
- **GUI client:** built with raylib. It reads the socket without waiting during its main loop, so the window stays responsive.

#### CLI features
- **Line editing and history:** the arrow keys move the cursor and bring back the previous commands, as in a shell. `Ctrl+C` or `Ctrl+D` leaves the client.
- **Tab completion:** `Tab` cycles through the commands which start with what is typed. The list depends on where the player is (not connected, exploring, in a combat, in a shop). The client guesses this state from the messages of the server, so it needs no extra command. With another server, only the completion may be less accurate.
- **Display:** colors for the server replies, the errors, combat instructions and the name of an enemy which can be spared. The screen is cleared after some successful commands (such as `move`). No color or screen clearing is written when the output is not a terminal.
- **Redirected input:** when the input is not a terminal (`printf 'connect kris\nlook\nquit\n' | ./tap_cli_client`), line editing is disabled and the lines are sent as they are.

**Why [linenoise](https://github.com/antirez/linenoise):** it is a small library (BSD license) with a non-blocking API. It fits in our `poll()` loop, so the client keeps receiving events while the user is typing, and the current line is redrawn after each message. It is downloaded as a Git submodule like our other libraries, with nothing to install on the system.

---

## 📡 Protocol Implementation
This section lists every difference between our server and RFC 42TAP.

### Error codes
Errors are sent as `ERR <code> <NAME> : <description>`. The RFC defines `ERR <code> <message>`: we keep the code and name, and add a readable description so a CLI player understands the problem without knowing the codes.

All the RFC codes are defined with their original number and name. The RFC does not cover many failure cases of our gameplay, so we added the following codes:

| Code | Name | Meaning |
| :--: | :--- | :------ |
| 127 | COMMAND_NOT_FOUND | Unknown command (same meaning as the shell exit status) |
| 202 | INVALID_USERNAME | Username is not 3 to 20 characters long, or contains a space |
| 203 | MISSING_USERNAME | `CONNECT` without a username |
| 204 | MISSING_NPC | Command sent without its NPC argument |
| 205 | MISSING_ITEM | Command sent without its item argument |
| 400 | NO_GROUP_INVITATION | `GROUP JOIN` without a valid invitation (none, or expired after 2 minutes) |
| 402 | IN_A_GROUP | `GROUP CREATE` or `GROUP JOIN` while already in a group |
| 402 | ALREADY_INVITED | The invited player already has a pending invitation |
| 402 | NOT_GROUP_LEADER | `GROUP INVITE` sent by a member who is not the leader |
| 403 | GROUP_NAME_TAKEN | `GROUP CREATE` with the name of an existing group |
| 404 | PLAYER_NOT_FOUND | Player not found |
| 404 | ROOM_NOT_FOUND | Room not found |
| 404 | QUEST_NOT_FOUND | Quest not found |
| 405 | ENTITY_SPARED | The enemy was spared and cannot be attacked again |
| 405 | ENTITY_DEFEATED | The boss was defeated (it stays in its room) and cannot be attacked again |
| 405 | NPC_NOT_SHOP | NPC is not a shop |
| 407 | NPC_NO_DIALOGUE | NPC has nothing to say |
| 408 | NPC_NOT_IN_ROOM | NPC exists but is in another room |
| 408 | ITEM_NOT_IN_ROOM | Item is not in the player's room |
| 409 | ITEM_NOT_WEAPON | `EQUIP` on an item which is not a weapon |
| 500 | NOT_IN_COMBAT | Combat command outside a combat |
| 501 | NOT_YOURN_TURN | Command sent during the enemy turn |
| 502 | ALREADY_IN_COMBAT | The enemy is already fighting another player |
| 600 | NO_MONEY | Not enough money |
| 700 | EMPTY_CHAT_MESSAGE | `CHAT` without a message |
| 900 | CONNEXION ERROR | Disconnected from the server (shares the code of `CONNECTION_FAILED`) |
| 904 | SYSTEM_ERROR | The server cannot start because of a system error |

### Connection
- On a new connection, the server sends the greeting of the RFC (`OK hello proto=1`), then `Use "connect [USERNAME]" to launch the game` to help a CLI player.
- Players are saved when they leave. Connecting with a saved username opens an extra step where the player answers `KEEP`, `DELETE` or `CHANGE <username>`, so a progression is never lost or overwritten by accident.

### Message format
- Replies end with an empty line (`\n\n`) to separate them visually in the CLI.
- Some messages are sent without the `OK` / `ERR` prefix (welcome message, saved username question, failed `KEEP` / `DELETE`).
- In the combat statistics, the name of an enemy which can be spared is written between `~` (`~Virovirokun~`), so a client can highlight it.

### Events
- Formats are more descriptive than in the RFC, for example `EVT ROOM PRESENCE ENTER: player <name> entered <room>`.
- `EVT STATS players=<n>` counts the players of the room, not of the whole server.
- Added events: `EVT TAKE ITEM` and `EVT DROP ITEM`, so players of a room see the items change.
- Group events are sent only to the concerned players:

| Event | Sent to | When |
| :---- | :------ | :--- |
| `EVT GROUP INVITE: <invited> has received an invite to join your group by <leader>` | The invited player | After a successful `GROUP INVITE` |
| `EVT GROUP JOIN: <player> has joined the group` | The other members of the group | After a successful `GROUP JOIN` |
| `EVT GROUP LEAVE: <player> has left the group` | The remaining members of the group | After `GROUP LEAVE`, `QUIT`, or a lost connection |

- Chat messages follow the RFC and are sent as events, one per scope:

| Event | Sent to |
| :---- | :------ |
| `EVT GLOBAL CHAT <username> <message>` | Every connected player |
| `EVT ROOM CHAT <username> <message>` | The players of the room of the sender |
| `EVT GROUP CHAT <username> <message>` | The members of the group of the sender (only the sender if there is no group) |

  The sender receives the event too. Everything after `<username>` is the message, which can contain spaces. That is why a username cannot contain a space (see `CONNECT`): the client can always find where the username ends.

- `GROUP CREATE` accepts an optional name (the RFC has none). Group names are unique.
- Only the leader can invite. A player who is already in a group cannot be invited.
- An invitation expires after **2 minutes**. A player has only one pending invitation at a time, and a new one is accepted once the previous one has expired.
- When the leader leaves, the first remaining member becomes the leader. When the last member leaves, the group is deleted.

---

## ⌨️ Commands
Commands are case-insensitive. The available commands depend on the current state of the player.

### Before joining the game
| Command | Description |
| :------ | :---------- |
| `CONNECT <username>` | Join the game (3 to 20 characters, no space) |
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
| `ITEM INFO <item id>` | Describe an item |
| `TALK <npc id>` | Talk to an NPC, or open its shop |
| `ATTACK <npc id>` | Start a combat |
| `QUEST <quest id>` | Describe one of your quests |
| `QUESTS` | List your quests |
| `STATUS` | Show your health and defense |
| `CHAT <GLOBAL\|ROOM\|GROUP> <message>` | Send a message to everyone, to the players of your room, or to your group |
| `GROUP CREATE [name]` | Create a group (default name: `<username>'s group`) |
| `GROUP INVITE <username>` | Invite a player to your group (leader only) |
| `GROUP JOIN` | Join the group of your last invitation |
| `GROUP LEAVE` | Leave your group |
| `GROUP INFO` | Show the name, the leader and the members of your group |
| `MINIGAMEPAUSE <ON\|OFF>` | Wait or not for `READY` before each combat mini game (`ON` by default, `OFF` for a client that shows the instructions itself, like the GUI) |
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

Before each mini game, the server sends the instructions then `- press [ENTER] to start -`: the mini game (and its timer) starts when the client sends `READY`. The CLI sends it when you press [ENTER].

Some enemies ask for a specific input:

| Input | When | Description |
| :---- | :--- | :---------- |
| `ACT CURE` | Your turn, against Virovirokun | Ask a question. Three right answers make the enemy spareable |
| `ACT <1\|2\|3>` | After `ACT CURE` | Answer the question within 30 seconds |
| `DODGE <left\|right>` | Turn of Virovirokun | Dodge the syringe before the time limit |
| `ACT CHECK <1\|2\|3>` | Your turn, against the Swatchlings | Look at the outfit of one Swatchling |
| `ACT COLD <1\|2\|3>` / `ACT WARM <1\|2\|3>` | Your turn, against the Swatchlings | Make one outfit colder or warmer (blue, green, yellow, orange, red). They can be spared when the three outfits are the same |
| `ACT IGNORE` | Your turn, against the Guard Dog | The dog comes closer (needed before petting it) |
| `ACT PET` / `ACT PLAY` | Your turn, against the Guard Dog | Pet it 3 times when it is close, then play with it to make it spareable |
| `ACT FEED` | Your turn, against the Guard Dog | Once per combat: its next attack hurts half as much |
| `SPACE` | Turn of the Guard Dog | Jump over the orange bones, stay on the ground for the blue ones |
| `ACT BOW` | Your turn, against K.Round | Loosen its crown. After 8 bows the crown falls and the combat ends. Each bow makes his attacks harder |
| `SPACE` | Turn of K.Round (roll) | Jump over K.Round when it rolls 👑, stay on the ground when it bounces 💫 |
| `UP` / `DOWN` | Turn of K.Round (lanes) | K.Round rolls on 3 lanes: go on the lane where no 👑 comes |
| `SPACE` | Turn of K.Round (boomerang) | Jump when K.Round 👑 comes, wait when he goes away 💨, he always comes back |
| Arrows | Turn of K.Round (knights) | Leave the 🐴 and ❗ cells (the knights strike in L) before the 💥 |
| `ACT CHECK` | Your turn, against the Queen | Her only act: she can't be spared and you can't flee, you have to win |
| `LEFT` / `RIGHT` | Turn of the Queen (acid bottles) | Leave the column under the ❗ before the bottle falls. Her other turns use the attacks of the other enemies, harder |
| `UP` / `DOWN` / `LEFT` / `RIGHT` | Turn of the Swatchlings | Move in the grid to avoid the row and the column of the bombs (arrow keys in the CLI client) |

### Shop
| Command | Description |
| :------ | :---------- |
| `ITEMS` | List the items for sale and your money |
| `BUY <item>` | Buy an item |
| `ITEM INFO <item id>` | Describe an item |
| `INVENTORY [--details]` | Show your inventory |
| `HELP [command]` | List the commands or explain one |
| `QUIT` | Leave the shop |

### Server console
| Command | Description |
| :------ | :---------- |
| `kill <username>` | Kill a player |
| `give <username> <item_id> <quantity>` | Give an item from the world data to a connected player (quantity 1 to 100) |
| `stop` / `quit` | Stop the server |

---

## 🗡 Combat System
*section describing your turn-based combat mechanics, damage formulas, initiative order, and additional combat commands (DEFEND, FLEE, etc.)*

---

## 📰 Quest System
*section explaining your quest progression mechanics, completion validation, and reward systems*

---

## 🌍 World Design
The world is inspired by the Cyber World of **Deltarune Chapter 2**. It is entirely described in [data/world_data.yaml](data/world_data.yaml).

### Story
Kris returns to the Dark World to talk to the Queen: she has stolen their moss, and Kris is angry. The other players are clones of Kris (it's magic).

1. **Open the way to the castle**, either by finding Spamton and buying the **Remote**, or by killing Guard Dog.
2. **Enter the castle** by fighting K.Round unless Guard Dog was pacified. Doors of the castle are locked, you need to find the second part of the key. You've got **Key A**.
3. **Get the Key B**, held by Susie. She only gives it in exchange for a **Chocolate Cake**.
4. **Cook the cake** with Ralsei, who needs three ingredients: a **Chocolate Bar** and **Wheat**, and **Milk** obtained by fighting the Holy Cow.
5. **Open the castle doors**, fight the Queen and win.

### Map
```text
 Queen Castle ─── Queen's Throne
      │
 Hall's Shop ──── Manor Entrance ─── Back Street ─── Cyber Field
                        │                                 │
                    City Too                         Trash Area
                        │                                 │
                  Road Traffic ──────── Cyber City ──── Carnival
                                         (start)
```
- **Main loop:** nine rooms, from Cyber City through the Manor Entrance and back by the Carnival, so the players can make a full circuit.
- **Optional branch:** from the Manor Entrance to the Hall's Shop, the Queen Castle and the Throne.
- **Special rooms:** the Egg Room (`???`, a nod to the hidden egg of Deltarune) and the Secret Room.

### NPC roles
| Role | Characters | Location |
| :--- | :--------- | :------- |
| Friends (dialogue, quests) | Susie | Back Street |
| | Ralsei | Carnival |
| Shops | Spamton | Cyber City, Trash Area |
| | Swatch | Hall's Shop |
| Enemies | Dummy | Cyber City |
| | Virovirokun | City Too |
| | Maus | Back Street |
| | KawKaw | Cyber Field |
| | Swatchlings | Queen Castle |
| Bosses | Guard Dog, K.Round | Manor Entrance |
| | Queen | Queen's Throne |
| | Sans | Secret Room |

### Item distribution
**In the rooms**

| Item | Type | Location |
| :--- | :--- | :------- |
| Sugar | Consumable (2 HP) | Almost every room |
| Bandage | Consumable (4 HP) | Carnival |
| Bandage Max | Consumable (8 HP) | City Too |
| Giga Salad | Consumable (5 HP) | Trash Area |
| Trefoil | Weapon (7 damage) | Cyber Field |
| EGG | Key item | Egg Room |

**In the shops** (prices in D$)

| Shop | Items |
| :--- | :---- |
| Spamton | Remote (1), Bandage (7), Bandage Max (14), Giga Salad (11), cd_bagel (16), Revive Mint (30), Ultimate Sword (100) |
| Swatch | Bandage (6), Bandage Max (13), Giga Salad (10), cd_bagel (15), Pixel Pudding (14, 30 HP), Acid Soda (22, 45 HP), Firewall Fondue (33, 70 HP), Revive Mint (29), Saber10 (45) |

Spamton sells the same consumables as Swatch, but 1 D$ more expensive. Only Swatch, before the Queen, sells the strong healing items.

Every player starts with a **Spoon** found in their kitchen (2 damage).

---

## 🔌 Server Logging
Every server log is printed in the terminal and written in a file.

**Log format**
```text
[LOG] [LEVEL] [dd/mm/YYYY-HH:MM:SS.mmm]: [source] > message
```
`source` is the client (`IP`, then `IP - username` once connected) or the server part which wrote the log (`Parser`, `GasterManager`, `Console`...). General server logs have no source.

Control characters in the source and the message are replaced by `?`, so a client cannot fake log lines or colors.

**Levels**
| Level | Color | Stream | Used for |
| :---: | :---: | :----: | :------- |
| `INFO` | grey | stdout | Normal activity |
| `WARN` | yellow | stderr | Refused actions and `ERR` replies sent to a client |
| `ERROR` | red | stderr | Failures (network, parsing, internal errors) |

**What is logged**
- Client connections and disconnections, with their IP address
- Commands received from the clients, with their parameters
- Responses sent to the clients, including the error codes (a multi-line response is written on one line, separated by `|`)
- World changes: movements, items taken or dropped, NPC interactions, combats
- Server console commands

**Output destinations**
- `stdout` and `stderr`, as listed above
- A new file for each server run: `logs/server_<date>_<time>.log`

**Monitoring**
## TODO

**Abuse patterns**
## TODO

---

## 🫂 Group Contributions
The task realized during this project for each member is listed below:
- [**roandrie | Overtekk**](https://github.com/Overtekk)
  - Server
  - CLI Client (core)

- [**nbuchy | buchy16**](https://github.com/buchy16)
  - GUI Client

- [**npillet | noemiepi**](https://github.com/noemiepi)
  - CLI Client (Connection through the CLI)
  - Events

---

## 🔨 Testing
There are no automatic tests: the following scenarios are run by hand.

**Setup**
1. Build everything with `make`
2. Start the server with `./tap_server`
3. In two other terminals, start `./tap_cli_client`, then type `connect kris` in one and `connect frisk` in the other

Both players start in the same room, **Cyber City** (`spawn`). Restart the server to reset the world.

### Multiplayer Functionality
| Step | Expected result |
| :--- | :-------------- |
| kris: `who` | kris and frisk are listed |
| kris: `move east` | frisk receives an `EVT ROOM PRESENCE` leave event |
| kris: `move west` | frisk receives an `EVT ROOM PRESENCE` enter event |
| kris: `take sugar` | frisk receives an `EVT TAKE ITEM` event |
| frisk: `take sugar` | Refused: the item is not in the room anymore |
| kris: `drop sugar` | frisk receives an `EVT DROP ITEM` event, and can take it |
| Close frisk's client with `quit`, then `who` | frisk is not listed anymore |
| Start it again and type `connect frisk` | The server proposes `KEEP`, `DELETE` or `CHANGE` |

### Groups
Start three clients: kris, frisk and a third player (`susie`).

| Step | Expected result |
| :--- | :-------------- |
| kris: `group invite frisk` | `ERR 401 NOT_IN_GROUP` |
| kris: `group create team` | `OK` |
| kris: `group create team` | `ERR 402 IN_A_GROUP` |
| frisk: `group create team` | `ERR 403 GROUP_NAME_TAKEN` |
| frisk: `group invite kris` | `ERR 401 NOT_IN_GROUP` |
| kris: `group invite frisk` | `OK`, frisk receives `EVT GROUP INVITE` |
| susie: `group create team2`, then `group invite frisk` | `ERR 402 ALREADY_INVITED` |
| frisk: `group join` | `OK`, kris receives `EVT GROUP JOIN` |
| frisk: `group invite susie` | `ERR 402 NOT_GROUP_LEADER` |
| kris: `group info` | Name, leader and the two members |
| kris: `chat group hello` | kris and frisk receive `EVT GROUP CHAT kris hello`, susie receives nothing |
| kris: `chat global hi all` | Everybody receives `EVT GLOBAL CHAT kris hi all` |
| kris: `chat room hi` | Only the players of the room receive `EVT ROOM CHAT kris hi` |
| Connect with `connect kris smith` | `ERR 202 INVALID_USERNAME` |
| frisk: `group leave` | kris receives `EVT GROUP LEAVE` |
| frisk: `group join` | `ERR 400 NO_GROUP_INVITATION` |
| kris: `group invite frisk`, wait 2 minutes, frisk: `group join` | `ERR 400 NO_GROUP_INVITATION` (expired) |
| kris: `group invite frisk`, frisk: `group join`, then close frisk's client | kris receives `EVT GROUP LEAVE` |


### Combat System
The `dummy` of the starting room is the easiest enemy: it has 11 HP and deals no damage. It's an example of who a combat will works.

| Step | Expected result |
| :--- | :-------------- |
| kris: `attack dummy` | The combat starts and the health of both fighters is shown |
| frisk: `attack dummy` | Refused with error `502`: the enemy is already fighting |
| kris: `move east` | Refused: only the combat commands are accepted |
| kris: `status` | Health of the player and of the enemy |
| kris: `act`, then `act check` | List of the actions, then the description of the enemy |
| kris: wait for `- Your turn -`, then `item` | List of the consumables |
| kris: `attack` | Damage is dealt, then the enemy plays its turn |
| Send a command during the enemy turn | Refused with error `501` |
| kris: `spare` or `flee` | The combat ends if it succeeds |
| Attack until the enemy has 0 HP | Victory message and rewards |

**Respawn:** kris types `move east`, then type `kill kris` in the server console. kris goes back to the starting room: `look` shows **Cyber City**, and `attack dummy` shows half of the maximum health.

### Quest Mechanics
## TODO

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
| [linenoise github](https://github.com/antirez/linenoise) | Official repo of the `linenoise` library (line editing in the CLI client) |

### Assets
Deltarune assets are created by Toby Fox and Temmie. They were gathered on [The Spriters Resource](https://www.spriters-resource.com/pc_computer/deltarune/asset/110448/).

### AI was used to:
- **As a teacher**: help understand notions that we don't understand, helping with the architecture and parts of the code. Everything is verified by us and understood. AI did not do this project. It was only used like a supervisor to see if things worked and if things were valid.
- **To be more efficient**: instead of writing boring code or the same code (e.g. `convert enum to str`), AI was asked to write this for us with clear instructions, then inspected. Helping us to speed up the process.
- **As a code-checker**: check if some part of the code is valid and if it's the best methods. Since we are learning C++, we didn't know the best approch.
- **To write this README**: AI helped to write and structure parts of this document, which we then reviewed.

---

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   config_messages.h                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 11:51:32 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/29 14:04:48 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <string>

#include "config/config.hpp"
#include "server/TCPEnumsType.hpp"
#include "utils/utils.h"


// ==============
// === SERVER ===
// ==============
# define NAME_EVENT	"EVT "


// ==============
// == ACTIONS ===
// ==============
# define ACT_SUCCESS_FLEE		"You take your shoes and flee with success!"
# define ACT_FAILED_FLEE		"You slipped on a rock. You didn't succeed!"
# define ACT_CANT_FLEE			"You can't run away from this fight!"
# define ACT_COMBAT_WON			"You won the combat."
# define ACT_COMBAT_LOSE		"You lose the combat."
# define ACT_SUCCESS_SPARE		"You spared the entity successfully!"
# define ACT_FAILED_SPARE		"The spared act have failed. Entity can't be spared."

# define ADMIN_KILL_CMD			"You have been killed by a god of an other world."


// ==============
// === SERVER ===
// ==============
# define QUIT_CMD					"QUIT"
# define CONNEXION_CLOSED			"Connection closed\n"
# define CONNEXION_CLOSED_CLIENT	"connection closed by the client."
# define SERVER_BYE					"bye"
# define DISCONNEXION_MSG			"left the game."
# define CONNEXION_FAREWELL			"OK " SERVER_BYE
# define SERVER_LISTENING_MSG		"OK hello proto=1\n"
# define SERVER_OK_CONNECTED		"connected"
# define LOG_QUIT_REQUEST			"requested graceful disconnect (QUIT)."
# define SERVER_LISTENING_PORT		"Server listening on port "
# define CONNEXION_DROPPED			"connection dropped (network error)."
# define ERR_DISCONNECTED_MSG		"disconnected because of a network error."
# define SERVER_HELLO				"hello proto=1"
# define SERVER_ASK_USERNAME		"Use \"connect [USERNAME]\" to launch the game"
# define COMBAT_MINIGAME_START		"- combat minigame started -"
# define COMBAT_MINIGAME_END		"- combat minigame ended -"
# define COMBAT_PRESS_ENTER			"- press [ENTER] to start -"
# define SPACE_CMD					"SPACE"
# define READY_CMD					"READY"
# define UP_CMD						"UP"
# define DOWN_CMD					"DOWN"
# define LEFT_CMD					"LEFT"
# define RIGHT_CMD					"RIGHT"
# define GRID_ROW_SEPARATOR			"|"

# define MAUSE_GAME_START			"Mauses are coming! Press [SPACE] to avoid them!"

inline std::string	userAlreadyExist(const std::string& player_name) {
	return (
		"\"" + player_name + "\" already exist. You can delete it with the \"delete\" command or keep the current progression with the \"keep\". "
		"You can change the username with the command \"change [NEW_USERNAME]\".");
}

inline std::string	messageGroupInvite(const std::string& player_name) { return "You have been invited to the group of " + player_name + " You have 2 minutes to accept."; }


// ==============
// === EVENTS ===
// ==============
inline std::string	SpawnEvent(const std::string& player_name) { return NAME_EVENT + event_to_string(EventType::SPAWN) + ": " + player_name + " joined the game \n" ;}
inline std::string	DespawnEvent(const std::string& player_name) { return NAME_EVENT + event_to_string(EventType::QUIT) + ": " + player_name + " left to another universe \n" ;}

inline std::string	EnterRoomEvent(const std::string& player_name, const std::string& zone_name) { return NAME_EVENT + event_to_string(EventType::ROOM_ENTER) + ": " + player_name + " entered " + zone_name + "\n" ;}
inline std::string	LeaveRoomEvent(const std::string& player_name, const std::string& zone_name) { return NAME_EVENT + event_to_string(EventType::ROOM_LEAVE) + ": " + player_name + " left " + zone_name + "\n" ;}

inline std::string	GroupInviteEvent(const std::string& player_name, const std::string& group_leader) { return NAME_EVENT + event_to_string(EventType::GROUP_INVITE) + ": " + player_name + " has received an invite to join your group by " + group_leader + "\n";}
inline std::string	ChatEvent(const std::string& scope_name, const std::string& player_name, const std::string& message) { return NAME_EVENT + scope_name + " " + event_to_string(EventType::CHAT) + " <" + player_name + "> " + message + "\n" ;}
inline std::string	GroupJoinEvent(const std::string& player_join_name) { return NAME_EVENT + event_to_string(EventType::GROUP_JOIN) + ": " + player_join_name + " has joined the group \n" ;}
inline std::string	GroupLeaveEvent(const std::string& player_left_name) { return NAME_EVENT + event_to_string(EventType::GROUP_LEAVE) + ": " + player_left_name + " has left the group \n" ;}

inline std::string	StatsPlayersEvent(const std::string& player_count) { return NAME_EVENT + event_to_string(EventType::STATS) + " players=" + player_count + "\n" ;}

inline std::string	TakeItemEvent(const std::string& player_name, const std::string& item_name, const std::string& item_type) { return NAME_EVENT + event_to_string(EventType::TAKE_ITEM) + ": " + player_name + " took item " + item_name + " (\"type\" " + item_type + ")\n" ;}
inline std::string	DropItemEvent(const std::string& player_name, const std::string& item_name, const std::string& item_type) { return NAME_EVENT + event_to_string(EventType::DROP_ITEM) + ": " + player_name + " dropped item " + item_name + " (\"type\" " + item_type + ")\n" ;}

inline std::string	StartFightEvent(const std::string& player_name) { return NAME_EVENT + event_to_string(EventType::START_COMBAT) + ": " + player_name + " started a fight\n" ;}
inline std::string	EndFightEvent(const std::string& player_name) { return NAME_EVENT + event_to_string(EventType::FINISH_COMBAT) + ": " + player_name + " finished fighting\n" ;}
inline std::string	DeathEvent(const std::string& player_name) { return NAME_EVENT + event_to_string(EventType::DEATH) + ": " + player_name + " died\n" ;}

inline std::string	GiveItemEvent(const std::string& item_id, int quantity) { return NAME_EVENT + event_to_string(EventType::GIVE_ITEM) + ": you received " + std::to_string(quantity) + "x " + item_id + "\n" ;}


// ==============
// ==== MAIN ====
// ==============
# define LOAD_FILE_FAILED	"Failed to load the world data file."
# define LOG_INVALID_DATA	"Server aborting: invalid world data configuration."
# define INVALID_DATA		"\n❌ Server aborting: invalid world data configuration.\n"


// ===============
// === SUCCESS ===
// ===============
# define SUCCESS_DATA_LOADED		"World Data loaded."
# define SUCCESS_DATA_GUI_LOADED	"World Data (gui) loaded!"

inline std::string	SuccessPlayerSpawned(const std::string& player_name, const std::string& zone_name) { return "new player \"" + player_name + "\" spawned in \"" + zone_name + "\"."; }
inline std::string	SuccessAddDefaultQuest(const std::string& player_name, const std::string& quests_list) { return "added default quest \"" + quests_list + "\" for player \"" + player_name + "\"."; }
inline std::string	SuccessAddDefaultWeapon(const std::string& player_name, const std::string& item_name) { return "added starting weapon \"" + item_name + "\" for player \"" + player_name + "\"."; }
inline std::string	SuccessPlayerMoved(const std::string& player_name, const std::string& old_zone, const std::string& new_zone) { return "moved player \"" + player_name + "\" from \"" + old_zone + "\" to \"" + new_zone + "\"."; }
inline std::string	SuccessCombatStarted(const std::string& player_name, const std::string& entity_id) { return "combat started between player \"" + player_name + "\" and \"" + entity_id + "\"."; }
inline std::string	SuccessPlayerRespawned(const std::string& player_name) { return "player \"" + player_name + "\" respawned at the spawn."; }
inline std::string	SuccessEntityDeleted(const std::string& entity_id) { return "entity \"" + entity_id + "\" has been deleted from the world."; }
inline std::string	SuccessPlayerKilledByAdmin(const std::string& player_name) { return "player \"" + player_name + "\" has been killed by the admin."; }
inline std::string	SuccessAdminKill(const std::string& player_name) { return "player \"" + player_name + "\" has been killed with success."; }
inline std::string	SuccessAdminGive(const std::string& player_name, const std::string& item_id, int quantity) { return "gave " + std::to_string(quantity) + "x \"" + item_id + "\" to player \"" + player_name + "\"."; }
inline std::string	SuccessPlayerEnteredShop(const std::string& player_name, const std::string& entity_name) { return "player \"" + player_name + "\" entered the shop of \"" + entity_name + "\"."; }
inline std::string	SuccessPlayerLeavedShop(const std::string& player_name) { return "player \"" + player_name + "\" left the shop."; }


// ==============
// ==== LOGS ====
// ==============
# define ITEM_NO			"ITEM NO"
# define ITEM_NO_INVENTORY	"ITEM NO INVENTORY"

// === (commands / connections) ===
inline std::string	logCommandEntered(const std::string& command) { return "entered command: \"" + command + "\"."; }
inline std::string	logCommandRejected(const std::string& command) { return "rejected command: \"" + command + "\"."; }
inline std::string	logClientConnected(int socket_fd) { return "connected to server (socket " + std::to_string(socket_fd) + ")."; }
inline std::string	logServerCommand(const std::string& command) { return "console command: \"" + command + "\"."; }


// === MANAGER ===
inline std::string	logDisconnectPlayer(const std::string& player_name) { return "player \"" + player_name + "\" has been disconnected and saved."; }
inline std::string	logErasePlayer(const std::string& player_name) { return "player \"" + player_name + "\" has been erased from the server."; }
inline std::string	logReconnectPlayer(const std::string& player_name) { return "player \"" + player_name + "\" reconnected."; }


// === SERVER (start / stop / console) ===
# define LOG_SERVER_STOPPED			"Server stopped."
# define LOG_SERVER_START_FAILED	"Server failed to start: "

inline std::string	logServerOpened(const std::string& ip, int port) { return "Server opened on \"" + ip + "/" + std::to_string(port) + "\"."; }
inline std::string	errSocketCreate(const std::string& reason) { return "can't create the listen socket: " + reason; }
inline std::string	errSocketBind(const std::string& reason) { return "can't bind the listen socket: " + reason; }
inline std::string	errSocketListen(const std::string& reason) { return "can't listen on the socket: " + reason; }
inline std::string	errSocketAccept(const std::string& reason) { return "can't accept a new client: " + reason; }
inline std::string	errPoll(const std::string& reason) { return "poll error: " + reason; }
inline std::string	logUnknownConsoleCommand(const std::string& command) { return "unknown console command: \"" + command + "\"."; }

// ===
//  PLAYER (connection) ===
# define LOG_JOINED_GAME			"joined the game."

inline std::string	logUsernameAlreadyExist(const std::string& username) { return "username \"" + username + "\" already exists (waiting for keep / delete / change)."; }
inline std::string	logKeepFailed(const std::string& username) { return "can't restore the saved player \"" + username + "\"."; }


// === PLAYER (items / dialogue) ===
inline std::string	logPlayerTook(const std::string& player_name, const std::string& item_name) { return "player \"" + player_name + "\" took item \"" + item_name + "\"."; }
inline std::string	logPlayerDropped(const std::string& player_name, const std::string& item_name) { return "player \"" + player_name + "\" dropped item \"" + item_name + "\"."; }
inline std::string	logPlayerEquipped(const std::string& player_name, const std::string& item_name) { return "player \"" + player_name + "\" equipped weapon \"" + item_name + "\"."; }
inline std::string	logPlayerTalked(const std::string& player_name, const std::string& npc_name) { return "player \"" + player_name + "\" talked to \"" + npc_name + "\"."; }
inline std::string	SuccessPlayerBought(const std::string& player_name, const std::string& item_id, const std::string& shop_id) { return "player \"" + player_name + "\" bought \"" + item_id + "\" from \"" + shop_id + "\"."; }
inline std::string	logPlayerNoMoney(const std::string& player_name, const std::string& item_id) { return "player \"" + player_name + "\" doesn't have enough money to buy \"" + item_id + "\"."; }
inline std::string	logPlayerUseConsumable(const std::string& item_id, int hp_gained) {return "You used " + item_id + ". You gained +" + std::to_string(hp_gained) + " HP."; }
inline std::string	logPlayerUseWeapon(const std::string& item_id) {return "You try to eat " + item_id + " but it broke your teeth."; }
inline std::string	logPlayerUseKey(const std::string& item_id) {return "Magically, + " + item_id + " has returned to your pocket."; }

# define SUCCESS_LEAVE_GROUP	"Successfully leave your group!"

inline std::string	successGroupCreated(const std::string& group_name) { return "Group " + group_name + " successfully created!"; }
inline std::string	successGroupInvited(const std::string& player_invited) { return player_invited + " was invited to your group."; }
inline std::string	successGroupJoined(const std::string& group_name) { return "Successfully joined " + group_name + "."; }


// === COMBAT ===
inline std::string	logCombatPlayerHit(const std::string& player_name, const std::string& entity_name, int damage, int hp, int max_hp) { return "[combat] player \"" + player_name + "\" hit \"" + entity_name + "\" for " + std::to_string(damage) + " damage (" + std::to_string(hp) + "/" + std::to_string(max_hp) + " HP left)."; }
inline std::string	logCombatEnemyHit(const std::string& entity_name, const std::string& player_name, int damage, int hp, int max_hp) { return "[combat] \"" + entity_name + "\" hit player \"" + player_name + "\" for " + std::to_string(damage) + " damage (" + std::to_string(hp) + "/" + std::to_string(max_hp) + " HP left)."; }
inline std::string	logCombatEnemyMissed(const std::string& entity_name, const std::string& player_name) { return "[combat] \"" + entity_name + "\" did no damage to player \"" + player_name + "\"."; }
inline std::string	logCombatItemUsed(const std::string& player_name, const std::string& item_name, int hp_gained) { return "[combat] player \"" + player_name + "\" used item \"" + item_name + "\" (+" + std::to_string(hp_gained) + " HP)."; }
inline std::string	logCombatAct(const std::string& player_name, const std::string& entity_name, const std::string& action) { return "[combat] player \"" + player_name + "\" used ACT \"" + action + "\" on \"" + entity_name + "\"."; }
inline std::string	logCombatFlee(const std::string& player_name, const std::string& entity_name, bool success) { return std::string("[combat] player \"") + player_name + "\" " + (success ? "fled from" : "failed to flee from") + " \"" + entity_name + "\"."; }
inline std::string	logCombatSpare(const std::string& player_name, const std::string& entity_name, bool success) { return std::string("[combat] player \"") + player_name + "\" " + (success ? "spared" : "failed to spare") + " \"" + entity_name + "\"."; }
inline std::string	logCombatWon(const std::string& player_name, const std::string& entity_name, const std::string& rewards) { return "[combat] player \"" + player_name + "\" won against \"" + entity_name + "\"" + (rewards.empty() ? "." : " (" + rewards + ")."); }
inline std::string	logCombatLost(const std::string& player_name, const std::string& entity_name) { return "[combat] player \"" + player_name + "\" lost against \"" + entity_name + "\"."; }
inline std::string	logCombatEnded(const std::string& player_name, const std::string& entity_name) { return "[combat] combat between player \"" + player_name + "\" and \"" + entity_name + "\" ended."; }


// === OK REPLIES (sent to the clients) ===
# define okHelpHandshakeCommand	"Available commands: \"CONNECT {username}\" | \"HELP {command}\" | \"QUIT\""
# define okHelpGameCommand		"Available commands: \"LOOK\" | \"MOVE {direction}\" | \"WHO\" | \"TAKE {id}\" | \"DROP {id}\" | \"INVENTORY\" | \"USE ITEM {item}\" "\
								"\"TALK {id}\" | \"ATTACK {id}\" | \"STATUS\" | \"QUEST {id}\" | \"QUESTS\" | \"EQUIP {id}\" | \"ITEM INFO {id}\" | "\
								"\"CHAT {scope} {message}\" | \"GROUP CREATE {name}\" | \"GROUP INVITE {username}\" | \"GROUP JOIN\" | \"GROUP LEAVE\" | \"GROUP INFO\" | \"HELP {command}\" | \"QUIT\""
# define okHelpCombatCommand	"Available commands: \"ATTACK\" | \"ACT {action}\" | \"ITEM {id}\" | \"SPARE\" | \"FLEE\" | \"STATUS\" | \"HELP {command}\""
# define okHelpShopCommmand		"Available commands: \"ITEMS\" | \"BUY {item}\" | \"ITEM INFO {id}\" | \"INVENTORY\" | \"QUIT\" | \"HELP {command}\""
# define okHelpLoggingCommand	"Available commands: \"KEEP\" | \"DELETE\" | \"change {username}\" | \"HELP {command}\" | \"QUIT\""

# define helpConnectCommand		"CONNECT: Connect you to the game with the provided username."
# define helpHelpCommand		"HELP: give information about a command."
# define helpQuitCommand		"QUIT: leave the game."
# define helpMinigamePauseCommand	"MINIGAMEPAUSE [ON/OFF]: wait for [ENTER] before each combat mini game (for the GUI)."
# define MINIGAME_PAUSE_ON		"The mini games wait for [ENTER] before starting."
# define MINIGAME_PAUSE_OFF		"The mini games start right away."

# define helpLookCommand		"LOOK: give informations about the current room (name, rooms connexion, players, items, entities...)"
# define helpMoveCommand		"MOVE: move to the next room using \"NORTH\", \"EAST\", \"WEST\", \"SOUTH\" if possible."
# define helpWhoCommand			"WHO: show the list of players connected."
# define helpTakeCommand		"TAKE: take the requested item from the room to your inventory."
# define helpDropCommand		"DROP: drop an item from your inventory into the current room."
# define helpInventoryCommand	"INVENTORY: show your current inventory and equipped weapon."
# define helpTalkCommand		"TALK: talk to the requested NPC in the current room."
# define helpAttackCommand		"ATTACK: attack the request NPC if it's an enemy and launch a combat."
# define helpStatusCommand		"STATUS: show your stats (HP, armor, luck...)"
# define helpQuestCommand		"QUEST: show information about the requested quest."
# define helpQuestsCommand		"QUESTS: show your current quests."
# define helpEquipCommand		"EQUIP: equip the requested item if it's a weapon."
# define helpInfoItemCommand	"ITEM INFO: give information about the requested item."
# define helpUseItemCommand		"USE ITEM: use an item"

# define helpChatCommand		"CHAT {scope}: send a message to the other players. Valid scope GLOBAL | ROOM | GROUP"
# define helpGroupCreateCommand	"GROUP CREATE: create a group with the provided name."
# define helpGroupInviteCommand	"GROUP INVITE: invite the requested player to your group."
# define helpGroupJoinCommand	"GROUP JOIN: join the group based of your last invitation."
# define helpGroupLeaveCommand	"GROUP LEAVE: leave your current group."
# define helpGroupInfoCommand	"GROUP INFO: get information about your current group."

# define helpCombatAttackCommand	"ATTACK: attack the current enemy with your weapon."
# define helpCombatActCommand		"ACT: show the list of action OR act with the requested action."
# define helpCombatItemCommand		"ITEM: show the list of your items OR use the requested item."
# define helpCombatSpareCommand		"SPARE: spare an enemy if possible."
# define helpCombatFleeCommand		"FLEE: try to flee based on your luck, your hp and the enemy HP."

# define helpShopItemsCommand	"ITEMS: show the list of available items to buy and their price."
# define helpShopBuyCommand		"BUY: buy the requested item if you have the funds."
# define helpShopQuitCommand	"QUIT: leave the shop."

# define helpKeepCommand		"KEEP: keep the current username and progression saved."
# define helpDeleteCommand		"DELETE: delete the progression of the current username and start fresh."
# define helpChangeCommand		"CHANGE: change the requested username and connect with it."

inline std::string	okTaken(const std::string& item) { return "taken=" + item; }
inline std::string	okDropped(const std::string& item) { return "dropped=" + item; }
inline std::string	okRoom(const std::string& room) { return "room=" + room; }
inline std::string	okEquipped(const std::string& item) { return item + " is now equipped!"; }
inline std::string	okTalk(const std::string& entity_name, const std::string& text) { return entity_name + ": \"" + text + "\""; }


// === COMBAT MESSAGES (sent to the clients) ===
# define defaultActMessage	"But nothing happened..."

inline std::string	actPlayerAttack(const std::string& entity_name, int damage, int bonus) {
	std::string msg = "You attacked " + entity_name + " with a strength of " + std::to_string(damage);
	if (bonus > 0)
		msg += " (bonus +" + std::to_string(bonus) + ")";
	return msg + ".";
}
inline std::string	actEnemyNoDamage(const std::string& entity_name) { return entity_name + " dealt no damage to you."; }
inline std::string	actEnemyAttack(const std::string& entity_name, int damage) { return entity_name + " attacked you with a strength of " + std::to_string(damage); }
inline std::string	actPlayerBlocked(const std::string& entity_name) { return "You blocked " + entity_name + " damage."; }
inline std::string	actDefaultActTalk(const std::string& entity_name) { return entity_name + " doesn't want to talk"; }

// === SHOP MESSAGES (sent to the clients) ===
# define logLeaveShop	"You've left the shop."

inline std::string	logEnterShop(const std::string& entity_name) { return "You've entered - " + entity_name + "'s shop -"; }


// ==============
// === ERRORS ===
// ==============
# define ERR_EMPTY_FILE				"Empty file."
# define ERR_NOT_ENOUGHT_LOCATIONS	"You need to have a least 8 different locations."
# define ERR_MISSING_LOCATIONS_KEY	"Missing locations. Did you forget? 😱"
# define ERR_MISSING_ITEMS_KEY		"Missing items. Did you forget? 😱"
# define ERR_MISSING_ENTITIES_KEY	"Missing entities. Did you forget? 😱"
# define ERR_MISSING_QUESTS_KEY		"Missing quests. Did you forget? 😱"
# define ERR_PARSING_FAILED			"PARSING FAILED: "
# define ERR_MISSING_SPAWN_KEY		"\"spawn\" is missing. Make sure a zone ID is named \"spawn\"."
# define ERR_FAILED_CREATE_SOCKET	"Failed to create client socket."
# define ERR_KILL_CMD				"usage: kill [player name]"
# define ERR_GIVE_CMD				"usage: give [player name] [item id] [quantity]"

inline std::string	errObject(const std::string& error) { return error; }

inline std::string	errCantFindPlayer(const std::string& player_name) { return "can't find player \"" + player_name + "\""; }
inline std::string	errCantFindItem(const std::string& item_name) { return "can't find item \"" + item_name + "\""; }
inline std::string	errCantFindRoom(const std::string& room_name) { return "can't find room \"" + room_name + "\""; }
inline std::string	errCantFindEntity(const std::string& entity_id) { return "can't find entity \"" + entity_id + "\""; }
inline std::string	errItemNotWeapon(const std::string& player_name, const std::string& item_name) { return "player \"" + player_name + "\" can't equip \"" + item_name + "\": not a weapon."; }
inline std::string	errCombatNotStarted(const std::string& player_name) { return "can't init combat for " + player_name + ". He has not started a combat yet."; }
inline std::string	errCantAttackNoCombat(const std::string& player_name) { return player_name + " can't attack. He has not started a combat yet."; }
inline std::string	errCantCheckNoCombat(const std::string& player_name) { return player_name + " has not started a combat yet. Can't check the status of his combat."; }
inline std::string	errCantGetPlayerRoom(const std::string& player_name) { return "can't get the room of \"" + player_name + "\"."; }
inline std::string	errEntityNotInRoom(const std::string& player_name, const std::string& entity_name) { return "player \"" + player_name + "\" can't interact with \"" + entity_name + "\": not in the room."; }
inline std::string	errEntityNotEnemy(const std::string& player_name, const std::string& entity_name) { return "player \"" + player_name + "\" can't fight \"" + entity_name + "\": not an enemy."; }
inline std::string	errEntityAlreadyInCombat(const std::string& player_name, const std::string& entity_name) { return "player \"" + player_name + "\" can't fight \"" + entity_name + "\": already in a combat."; }
inline std::string	errEntityHasBeenDefeated(const std::string& player_name, const std::string& entity_name) { return "player \"" + player_name + "\" can't fight \"" + entity_name + "\": it has been defeated previously."; }
inline std::string	errEntityHasBeenSpared(const std::string& player_name, const std::string& entity_name) { return "player \"" + player_name + "\" can't fight \"" + entity_name + "\": it has been spared previously."; }
inline std::string	errEntityNotShop(const std::string& entity_name) { return "\"" + entity_name + "\" not a shop."; }
inline std::string	errItemNotInRoom(const std::string& player_name, const std::string& item_name) { return "player \"" + player_name + "\" can't take item \"" + item_name + "\": not in the room."; }
inline std::string	errItemNotInInventory(const std::string& player_name, const std::string& item_name) { return "player \"" + player_name + "\" doesn't have item \"" + item_name + "\" in the inventory."; }
inline std::string	errCantKillPlayer(const std::string& player_name) { return "can't kill '" + player_name + "': player not found."; }
inline std::string	errCantGivePlayer(const std::string& player_name) { return "can't give to '" + player_name + "': player not found."; }
inline std::string	errCantGiveItem(const std::string& item_id) { return "can't give '" + item_id + "': item doesn't exist."; }
inline std::string	errCantGiveQuantity(const std::string& quantity, int max) { return "invalid quantity '" + quantity + "': expected a number from 1 to " + std::to_string(max) + "."; }
inline std::string	errInventoryFull(const std::string& player_name) { return player_name + " Inventory full"; }


// === ERRORS - TCP LOGS (same info as the TCP_responses.cpp errors) ===
# define ERR_LOG_MISSING_USERNAME	"missing username."
# define ERR_LOG_INVALID_USERNAME	"invalid username (3 to 20 characters, no space)."
# define ERR_LOG_NAME_IN_USE		"username already used by a connected player."
# define ERR_LOG_NAME_INVALID_GASTER	"user can't use the name \"gaster\"."
# define ERR_LOG_NAME_INVALID_SANS		"user can't use the name \"sans\"."
# define ERR_LOG_BAD_DIRECTION		"invalid movement direction (not north/south/east/west)."
# define ERR_LOG_NPC_NOT_FOUND		"requested NPC is not in the room."
# define ERR_LOG_NPC_NO_DIALOGUE	"requested NPC has no dialogue."
# define ERR_LOG_MISSING_NPC		"missing NPC argument."


// === ERRORS - CLIENT CONNECTION ===
# define ERR_CONNECTION_FAILED		"Connection have failed. Try to reconnect using the \"connect\" command."

inline std::string	errIncorrectPort() { return "Incorrect port. Use: " + std::to_string(SERVER_PORT); }
inline std::string	errInvalidIp(const std::string& ip) { return "Invalid IP address: " + ip; }
inline std::string	errConnectionFailed(const std::string& ip, int port) { return "Connection to server failed (" + ip + ":" + std::to_string(port) + ")."; }


// === ERRORS - MANAGERS ===
// -- GasterManager --
inline std::string	errDialogueNotFound(const std::string& entity_id, const std::string& key) { return "can't find dialogue \"" + key + "\" for entity \"" + entity_id + "\"."; }
inline std::string	errQuestNotExist(const std::string& quest_id) { return "\"" + quest_id + "\" doesn't exist."; }

// --- ShopManager --
inline std::string	errShopItemRemove(const std::string& entity_id, const std::string& item_id) { return "Can't delete \"" + item_id + "\" from \"" + entity_id + "\"."; }


// === ERRORS - PARSER (server) ===
# define STAGE_REASON_NOT_MAP			"not a map"
# define STAGE_REASON_BAD_CONDITION		"invalid condition (valid are \"completed\" or \"have\")."

inline std::string	errNotEnoughQuests(size_t found) { return "You need to have a least 3 quests. Only " + std::to_string(found) + " found."; }
inline std::string	errInvalidStageQuest(const std::string& entity_id, const std::string& quest_id) { return "Invalid quest id for dialogue stage of entity \"" + entity_id + "\" (" + quest_id + ")."; }
inline std::string	errItemMissingType(const std::string& id) { return id + " missing type for this item. Use: WEAPON, KEY or CONSUMABLE."; }
inline std::string	errEntityMissingType(const std::string& id) { return id + " missing type for this entity. Use: ENEMY, BOSS, NPC or SHOP."; }
inline std::string	errNameEmpty(const std::string& id) { return id + " name can't be empty."; }
inline std::string	errDescEmpty(const std::string& id) { return id + " description can't be empty."; }
inline std::string	errNotPositive(const std::string& id) { return id + " invalid integer. Need to be positive."; }
inline std::string	warnDialogueIgnored(const std::string& entity_id) { return "Dialogues will be ignored for \"" + entity_id + "\" because it as custom behavior."; }
inline std::string	warnDialogueNotScalar(const std::string& entity_id, const std::string& key) { return "Dialogue not scalar for \"" + entity_id + " \" and key:\"" + key + "\""; }
inline std::string	warningStockMapButNotShopType(const std::string& entity_id) { return "\"" + entity_id + "\" have a stock_shop but is not of type shop. It will not be registered."; }
inline std::string	errInvalidDialogueKey(const std::string& entity_id, const std::string& key) { return "invalid dialogue key \"" + key + "\" for entity \"" + entity_id + "\"."; }
inline std::string	errInvalidStage(const std::string& entity_id, const std::string& reason) { return "invalid dialogue stage for entity \"" + entity_id + "\" : invalid = " + reason; }
inline std::string	errInvalidItemStock(const std::string& entity_id, const std::string& item_id) { return "\"" + entity_id + "\" have an unkown item is in stock shop (\"" + item_id + "\")";}
inline std::string	stageReasonNotPositive(int last_stage) { return std::to_string(last_stage) + "."; }
inline std::string	stageReasonNotIncreasing(int last_stage, int previous) { return std::to_string(last_stage) + " must be greater than previous stage " + std::to_string(previous) + "."; }
inline std::string	stageReasonMissingKey(int last_stage) { return "missing dialogue key: " + std::to_string(last_stage); }


// === ERRORS - PARSER (gui) ===
inline std::string	errMissingResource(const std::string& id, const std::string& kind) { return "'" + id + "' missing " + kind + "."; }
inline std::string	errBadResourceExt(const std::string& id, const std::string& kind, const std::string& allowed) { return "'" + id + "' " + kind + " must be in " + allowed + "."; }
inline std::string	errCantFindPlayerZone(const std::string& player_name) { return "can't find the zone of player '" + player_name + "'."; }
inline std::string	errBadMovement(const std::string& player_name, const std::string& player_zone, const std::string& direction) { return "bad direction \"" + direction + "\" for player \"" + player_name + "\" in zone \"" + player_zone + "\"."; }


// === ERRORS - OTHER ===
inline std::string	errRandomGenerationBounds(int min, int max) { return std::to_string(min) + " superior to " + std::to_string(max); }

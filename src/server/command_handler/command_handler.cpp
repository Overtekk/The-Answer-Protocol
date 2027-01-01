/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command_handler.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/08 10:47:46 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/29 14:02:57 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <string>
# include <unordered_map>
# include <tuple>

# include "server/CommandHandler.hpp"
# include "server/TCPSession.hpp"
# include "server/TCPEvent.hpp"
# include "server/TCPEnumsType.hpp"
# include "server/manager/GasterManager.hpp"
# include "server/Logger.hpp"
# include "protocol/TCPError.hpp"
# include "config/Enums.hpp"
# include "config/config_messages.h"
# include "utils/utils.h"

# define MAX_GIVE_QUANTITY	100


// ============================================================================
// =========================       METHODS      ===============================
// ============================================================================
// --- CONSTRUCTOR ---
CommandHandler::CommandHandler(GasterManager& manager, TCPEvent& evt_handler):
	_manager(manager),
	_evt_handler(evt_handler) {}


// ============================================================================
// =========================       PUBLIC      ================================
// ============================================================================
// * Check the line of the current session and return the correct command. *
void	CommandHandler::processCommand(TCPSession& session, const std::string& raw_line) {
	// Client is connected but not 'in game'.
	if (session.getSessionState() == SessionState::CONNECTED)
		handleHandshake(session, raw_line);

	// Client is connected but need to do something with the current username
	else if (session.getSessionState() == SessionState::LOGGING)
		handleUsernameLoggingCommand(session, raw_line);

	// Client is 'in game'.
	else if (session.getSessionState() == SessionState::AUTHENTICATED) {
		// Client is in a combat
		if (session.getSubSessionState() == SubSessionState::IN_COMBAT)
			handleCombatCommand(session, raw_line);

		else if (session.getSubSessionState() == SubSessionState::IN_SHOP)
			handleShopCommand(session, raw_line);

		else
			handleGameCommand(session, raw_line);
	}
}


// * Handle the commands typed in the server console. *
void	CommandHandler::processAdminCommand(const std::string& raw_line, std::unordered_map<int, std::unique_ptr<TCPSession>>& sessions) {
	std::string raw_command = clean_line(raw_line);

	std::tuple<std::string, std::string> packed_cmd = extract_command_and_args(raw_command);
	std::string command = std::get<0>(packed_cmd);
	std::string& argument = std::get<1>(packed_cmd);

	if (command == "KILL") {
		if (argument.empty()) {
			print_log_warn("Console", ERR_KILL_CMD);
			return;
		}

		ReturnState state = _manager.adminKill(argument);
		if (state == ReturnState::VALID)
			print_log("Console", SuccessAdminKill(argument));
		else
			print_log_warn("Console", errCantKillPlayer(argument));
	}
	else if (command == "GIVE") {
		// Read from the end: a player name can contain spaces, an item id can't
		std::string player_name = argument;
		std::string quantity_str = pop_last_word(player_name);
		std::string item_id = pop_last_word(player_name);
		if (player_name.empty()) {
			print_log_warn("Console", ERR_GIVE_CMD);
			return;
		}

		int quantity = parse_quantity(quantity_str, MAX_GIVE_QUANTITY);
		if (quantity == 0) {
			print_log_warn("Console", errCantGiveQuantity(quantity_str, MAX_GIVE_QUANTITY));
			return;
		}

		lower_the_string(item_id);

		ReturnState state = _manager.adminGive(player_name, item_id, quantity);
		if (state == ReturnState::VALID) {
			print_log("Console", SuccessAdminGive(player_name, item_id, quantity));
			// Tell the player. An "EVT" line: the GUI skips it, an unexpected "OK" would block its reply queue
			for (auto& it : sessions) {
				if (it.second->getUsername() == player_name)
					it.second->add_msg_to_buffer(GiveItemEvent(item_id, quantity));
			}
		}
		else if (state == ReturnState::PLAYER_NOT_FOUND)
			print_log_warn("Console", errCantGivePlayer(player_name));
		else
			print_log_warn("Console", errCantGiveItem(item_id));
	}
}


// If a player is disconnected other than with the "QUIT" command, the player need to be properly disconnected (finish the combat, clear the ptr...)
void	CommandHandler::clearDisconnectedPlayer(TCPSession &session) {
	const std::string player_name = session.getUsername();

	// If the player already left with "QUIT" (ex: ctrl + c right after), he is already saved: nothing to do.
	if (player_name.empty() || !_manager.checkIfUserExist(session.getUsername()))
		return;

	const std::string zone = _manager.getPlayerRoom(player_name);
	const std::vector<std::string> mates = _manager.getGroupMates(player_name);
	_manager.disconnectPlayer(session.getUsername());
	_evt_handler.tcpSpawnEvent(player_name, zone, false);
	_evt_handler.tcpGroupEvent(session, GroupEventType::LEAVE, mates);
}


// * Make the enemies play and send their messages to the right players. Called by the server loop. *
void	CommandHandler::updateCombats(std::unordered_map<int, std::unique_ptr<TCPSession>>& sessions) {
	std::vector<CombatMessage> messages = _manager.updateCombats();

	for (const CombatMessage& message : messages) {
		// Find the session of the player (the manager only knows names, not sockets)
		for (auto& it : sessions) {
			TCPSession& session = *it.second;
			if (session.getUsername() != message.player_name)
				continue;

			session.add_msg_to_buffer(getTCP_OK_operation(message.text), !message.silent);
			if (message.combat_over)
				session.setSubSessionState(SubSessionState::MOVING);
			break;
		}
	}
}


void	CommandHandler::sendMessages(std::unordered_map<int, std::unique_ptr<TCPSession>> &sessions) {
	if (_chat_messages.empty())
		return;

	for (auto& it : _chat_messages) {
		for (const auto& player : it.player_list) {

			for (auto& it_session : sessions) {
				if (it_session.second->getUsername() != player)
					continue;

				it_session.second->add_msg_to_buffer(it.message);
			}
		}
	}

	_chat_messages.clear();
}


// ============================================================================
// =========================       PRIVATE      ===============================
// ============================================================================
// * Handling commands before the client is in game. *
void	CommandHandler::handleHandshake(TCPSession& session, const std::string& raw_line) {
	// Clear the line received
	std::string raw_command = clean_line(raw_line);
	print_server_log_message(session, logCommandEntered(raw_command));

	// Get the command and the arguments
	std::tuple<std::string, std::string> packed_cmd = extract_command_and_args(raw_command);
	std::string command = std::get<0>(packed_cmd);
	std::string& argument = std::get<1>(packed_cmd);

	// Check if command exist
	HandshakeCommand cmd;
	if (!parseHandshakeCommand(command, cmd)) {
		commandUnknown(session, command);
		return;
	}

	// Call the good command
	switch (cmd) {
		case HandshakeCommand::CONNECT:	commandConnect(session, argument);		break;
		case HandshakeCommand::QUIT:	commandQuit(session, argument);			break;
		case HandshakeCommand::HELP:	commandHelpHandShake(session, argument);	break;
		default:						commandUnknown(session, command);
	}

	return;
}


// * Handling commands when the client is in game. *
void	CommandHandler::handleGameCommand(TCPSession& session, const std::string& raw_line) {
	// Clear the line received
	std::string raw_command = clean_line(raw_line);
	print_server_log_message(session, logCommandEntered(raw_command));

	// Get the command and the arguments
	std::tuple<std::string, std::string> packed_cmd = extract_command_and_args(raw_command);
	std::string command = std::get<0>(packed_cmd);
	std::string& argument = std::get<1>(packed_cmd);

	// Check if command exist (two-words command first, ex: "QUEST INFO [QUEST]")
	GameCommand cmd;
	std::tuple<std::string, std::string> packed_sub_cmd = extract_command_and_args(argument);
	std::string compound_command = command + " " + std::get<0>(packed_sub_cmd);
	if (!argument.empty() && parseGameCommand(compound_command, cmd)) {
		command = compound_command;
		argument = std::get<1>(packed_sub_cmd);
	}
	else if (!parseGameCommand(command, cmd)) {
		commandUnknown(session, command);
		return;
	}

	// Call the good command
	switch (cmd) {
		case GameCommand::QUIT:			commandQuit(session, argument);			break;
		case GameCommand::WHO:			commandWho(session, argument);			break;
		case GameCommand::LOOK:			commandLook(session, argument);			break;
		case GameCommand::MOVE:			commandMove(session, argument);			break;
		case GameCommand::TAKE:			commandTake(session, argument);			break;
		case GameCommand::DROP:			commandDrop(session, argument);			break;
		case GameCommand::STATUS:		commandStatus(session, argument);		break;
		case GameCommand::INVENTORY:	commandInventory(session, argument);	break;
		case GameCommand::QUESTS:		commandQuests(session, argument);		break;
		case GameCommand::QUEST:		commandQuestInfo(session, argument);	break;
		case GameCommand::TALK:			commandTalk(session, argument);			break;
		case GameCommand::ATTACK:		commandAttack(session, argument);		break;
		case GameCommand::ITEM_INFO:	commandItemStat(session, argument);		break;
		case GameCommand::USE_ITEM:		commandUseItem(session, argument);		break;
		case GameCommand::EQUIP:		commandEquip(session, argument);		break;
		case GameCommand::HELP:			commandHelpGame(session, argument);		break;
		case GameCommand::CHAT_GLOBAL:	commandChat(session, argument, ChatScope::GLOBAL);	break;
		case GameCommand::CHAT_ROOM:	commandChat(session, argument, ChatScope::LOCAL);	break;
		case GameCommand::CHAT_GROUP:	commandChat(session, argument, ChatScope::GROUP);	break;
		case GameCommand::GROUP_CREATE:	commandGroupCreate(session, argument);	break;
		case GameCommand::GROUP_INVITE:	commandGroupInvite(session, argument);	break;
		case GameCommand::GROUP_JOIN:	commandGroupJoin(session, argument);	break;
		case GameCommand::GROUP_LEAVE:	commandGroupLeave(session, argument);	break;
		case GameCommand::GROUP_INFO:	commandGroupInfo(session, argument);	break;
		// for the GUI
		case GameCommand::SHOWMYMONEYPLS: commandGUIShowMoney(session, argument);	break;
		case GameCommand::MINIGAME_PAUSE: commandGUIMinigamePause(session, argument);	break;
		default:						commandUnknown(session, command);
	}

	return;
}


// * Handling commands when the client is in combat. *
void	CommandHandler::handleCombatCommand(TCPSession &session, const std::string &raw_line) {
	// Clear the line received
	std::string raw_command = clean_line(raw_line);

	// the player has read the instructions of the mini game
	if (raw_command == READY_CMD) {
		_manager.startMinigame(session.getUsername());
		return;
	}

	// in a combat mini game
	if (raw_command == SPACE_CMD) {
		if (_manager.isInMinigame(session.getUsername())) {
			_manager.addMinigamePress(session.getUsername());
		}
		return;
	}

	// move in a combat mini game
	Direction direction;
	if (parseMinigameMove(raw_command, direction)) {
		if (_manager.isInMinigame(session.getUsername())) {
			_manager.addMinigameMove(session.getUsername(), direction);
		}
		return;
	}

	print_server_log_message(session, logCommandEntered(raw_command));

	// if the player need to input something during a battle
	if (_manager.isWaitingInput(session.getUsername())) {
		lower_the_string(raw_command);

		// send his input
		for (const std::string& msg : _manager.combatEnemyInput(session.getUsername(), raw_command))
			session.add_msg_to_buffer(getTCP_OK_operation(msg));

		return;
	}

	// Get the command and the arguments
	std::tuple<std::string, std::string> packed_cmd = extract_command_and_args(raw_command);
	std::string command = std::get<0>(packed_cmd);
	std::string& argument = std::get<1>(packed_cmd);

	// Check if command exist (two-words command first, ex: "ITEM [MOUSE]")
	CombatCommand cmd;
	std::tuple<std::string, std::string> packed_sub_cmd = extract_command_and_args(argument);
	std::string compound_command = command + " " + std::get<0>(packed_sub_cmd);
	if (!argument.empty() && parseCombatCommand(compound_command, cmd)) {
		command = compound_command;
		argument = std::get<1>(packed_sub_cmd);
	}
	else if (!parseCombatCommand(command, cmd)) {
		commandUnknown(session, command);
		return;
	}
	else if (!manageCombatTurn(session))
		return;

	// Call the good command
	switch (cmd) {
		case CombatCommand::ATTACK:			commandCombatAttack(session, argument);	break;
		case CombatCommand::STATUS:			commandCombatStatus(session, argument);	break;
		case CombatCommand::ACT:			commandCombatAct(session, argument);	break;
		case CombatCommand::FLEE:			commandCombatFlee(session, argument);	break;
		case CombatCommand::SPARE:			commandCombatSpare(session, argument);	break;
		case CombatCommand::ITEM:			commandCombatItem(session, argument);	break;
		case CombatCommand::HELP:			commandHelpCombat(session, argument);	break;
		default:							commandUnknown(session, command);
	}

	return;
}


// * Handling commands when the client is in a shop. *
void	CommandHandler::handleShopCommand(TCPSession &session, const std::string &raw_line) {
	// Clear the line received
	std::string raw_command = clean_line(raw_line);
	print_server_log_message(session, logCommandEntered(raw_command));

	// Get the command and the arguments
	std::tuple<std::string, std::string> packed_cmd = extract_command_and_args(raw_command);
	std::string command = std::get<0>(packed_cmd);
	std::string& argument = std::get<1>(packed_cmd);

	// Check if command exist (two-words command first, ex: "ITEM [MOUSE]")
	ShopCommand cmd;
	std::tuple<std::string, std::string> packed_sub_cmd = extract_command_and_args(argument);
	std::string compound_command = command + " " + std::get<0>(packed_sub_cmd);
	if (!argument.empty() && parseShopCommand(compound_command, cmd)) {
		command = compound_command;
		argument = std::get<1>(packed_sub_cmd);
	}
	else if (!parseShopCommand(command, cmd)) {
		commandUnknown(session, command);
		return;
	}

	// Call the good command
	switch (cmd) {
		case ShopCommand::ITEMS:		commandShopItems(session, argument);	break;
		case ShopCommand::ITEM_INFO:	commandItemStat(session, argument);		break;
		case ShopCommand::INVENTORY:	commandInventory(session, argument);	break;
		case ShopCommand::BUY:			commandShopBuy(session, argument);		break;
		case ShopCommand::QUIT:			commandShopQuit(session, argument);		break;
		case ShopCommand::HELP:			commandShopHelp(session, argument);		break;
		default:						commandUnknown(session, command);
	}

	return;
}


// * Handling commands when the client have the same username than an existing player. *
void	CommandHandler::handleUsernameLoggingCommand(TCPSession &session, const std::string &raw_line) {
	std::string raw_command = clean_line(raw_line);
	print_server_log_message(session, logCommandEntered(raw_command));

	// Get the command and the arguments
	std::tuple<std::string, std::string> packed_cmd = extract_command_and_args(raw_command);
	std::string command = std::get<0>(packed_cmd);
	std::string& argument = std::get<1>(packed_cmd);

	// Check if command exist
	UsernameLoggingCommand cmd;
	if (!parseUsernameLoggingCommand(command, cmd)) {
		commandUnknown(session, command);
		return;
	}

	switch (cmd) {
		case UsernameLoggingCommand::CHANGE:	commandLoggingUsernameChange(session, argument);	break;
		case UsernameLoggingCommand::KEEP:		commandLoggingUsernameKeep(session, argument);		break;
		case UsernameLoggingCommand::DELETE:	commandLoggingUsernameErase(session, argument);		break;
		case UsernameLoggingCommand::QUIT:		commandQuit(session, argument);						break;
		case UsernameLoggingCommand::HELP:		commandHelpLogging(session, argument);				break;
		default:								commandUnknown(session, command);
	}
}


// ============================================================================
// =========================      COMMANDS      ===============================
// ============================================================================
// === UNKOWN ===
void	CommandHandler::commandUnknown(TCPSession& session, std::string& command) {
	print_server_log_warning(session, logCommandRejected(command));
	session.add_msg_to_buffer(getTCP_error(TCPErrorCode::COMMAND_NOT_FOUND));
	return;
}


// === COMMON COMMANDS ===
void	CommandHandler::commandQuit(TCPSession& session, std::string& argument) {
	std::ignore = argument;
	print_server_log_message(session, LOG_QUIT_REQUEST);

	const std::string player_name = session.getUsername();

	if (_manager.checkIfUserExist(player_name)) {
		const std::string zone = _manager.getPlayerRoom(player_name);
		const std::vector<std::string> mates = _manager.getGroupMates(player_name);

		// disconnect the player from the world
		_manager.disconnectPlayer(player_name);
		_evt_handler.tcpSpawnEvent(player_name, zone, false);
		_evt_handler.tcpGroupEvent(session, GroupEventType::LEAVE, mates);
	}

	session.setSessionState(SessionState::CLOSING);
	session.add_msg_to_buffer(getTCP_OK_operation(SERVER_BYE));
	return;
}


void	CommandHandler::commandCombatStatus(TCPSession &session, std::string& argument) {
	std::ignore = argument;

	session.add_msg_to_buffer(getTCP_OK_operation(_manager.getCombatStatus(session.getUsername())));
}


// === HANDSHAKE COMMANDS ===
void	CommandHandler::commandConnect(TCPSession& session, std::string& argument) {
	if (argument.empty()) {
		print_server_log_warning(session, ERR_LOG_MISSING_USERNAME);
		session.add_msg_to_buffer(getTCP_error(TCPErrorCode::MISSING_USERNAME));
		return;
	}

	if (argument.length() < 3 || argument.length() > 20) {
		print_server_log_warning(session, ERR_LOG_INVALID_USERNAME);
		session.add_msg_to_buffer(getTCP_error(TCPErrorCode::INVALID_USERNAME));
		return;
	}

	if (argument.find_first_of(" \t") != std::string::npos) {
		print_server_log_warning(session, ERR_LOG_INVALID_USERNAME);
		session.add_msg_to_buffer(getTCP_error(TCPErrorCode::INVALID_USERNAME));
		return;
	}

	std::string copy_username = argument;
	lower_the_string(copy_username);
	if (copy_username == "gaster") {
		print_server_log_warning(session, ERR_LOG_NAME_INVALID_GASTER);
		session.add_msg_to_buffer("No. You Can'T");
		return;
	}
	if (copy_username == "sans") {
		print_server_log_warning(session, ERR_LOG_NAME_INVALID_SANS);
		session.add_msg_to_buffer("Well... Someone already took that name.");
		return;
	}

	if (_manager.checkIfUserExist(argument)) {
		print_server_log_warning(session, ERR_LOG_NAME_IN_USE);
		session.add_msg_to_buffer(getTCP_error(TCPErrorCode::NAME_IN_USE));
		return;
	}

	if (_manager.checkIfPlayerExist(argument)) {
		print_server_log_message(session, logUsernameAlreadyExist(argument));
		session.add_msg_to_buffer(userAlreadyExist(argument));
		session.setSessionState(SessionState::LOGGING);
		session.setTmpUsername(argument);
		return;
	}

	session.setUsername(argument);
	session.setSessionState(SessionState::AUTHENTICATED);
	_manager.createPlayer(argument);;

	const std::string player_name = session.getUsername();
	const std::string zone = _manager.getPlayerRoom(player_name);

	print_server_log_message(session, LOG_JOINED_GAME);
	_evt_handler.tcpSpawnEvent(player_name, zone, true);
	session.add_msg_to_buffer(getTCP_OK_operation(SERVER_OK_CONNECTED));
	return;
}


void	CommandHandler::commandHelpHandShake(TCPSession &session, std::string &argument) {
	// No argument: show the general list
	if (argument.empty()) {
		session.add_msg_to_buffer(getTCP_OK_operation(okHelpHandshakeCommand));
		return;
	}

	captalize_the_string(argument);

	// Unknown command: show the general list
	HandshakeCommand	help_cmd;
	if (!parseHandshakeCommand(argument, help_cmd)) {
		session.add_msg_to_buffer(getTCP_OK_operation(okHelpHandshakeCommand));
		return;
	}

	switch (help_cmd) {
		case HandshakeCommand::CONNECT:	session.add_msg_to_buffer(getTCP_OK_operation(helpConnectCommand));	break;
		case HandshakeCommand::QUIT:	session.add_msg_to_buffer(getTCP_OK_operation(helpQuitCommand));	break;
		case HandshakeCommand::HELP:	session.add_msg_to_buffer(getTCP_OK_operation(helpHelpCommand));	break;
	}
	return;
}


// ============================================================================
// =========================        ERRORS      ===============================
// ============================================================================
void	CommandHandler::sendErrorToUser(TCPSession& session, ReturnState return_error) {
	std::string error_msg = "";

	switch (return_error) {
		case ReturnState::ENTITY_NOT_ENEMY:				error_msg = getTCP_error(TCPErrorCode::NPC_NOT_HOSTILE);			break;
		case ReturnState::PLAYER_NOT_FOUND:				error_msg = getTCP_error(TCPErrorCode::PLAYER_NOT_FOUND);			break;
		case ReturnState::ENTITY_NOT_FOUND:				error_msg = getTCP_error(TCPErrorCode::NPC_NOT_FOUND);			break;
		case ReturnState::ROOM_NOT_FOUND:				error_msg = getTCP_error(TCPErrorCode::ROOM_NOT_FOUND);			break;
		case ReturnState::ITEM_NOT_FOUND:				error_msg = getTCP_error(TCPErrorCode::ITEM_NOT_FOUND);			break;
		case ReturnState::QUEST_NOT_FOUND:				error_msg = getTCP_error(TCPErrorCode::QUEST_NOT_FOUND);			break;
		case ReturnState::ENTITY_NOT_IN_PLAYER_ROOM:	error_msg = getTCP_error(TCPErrorCode::NPC_NOT_FOUND);			break;
		case ReturnState::ITEM_NOT_IN_PLAYER_ROOM:		error_msg = getTCP_error(TCPErrorCode::ITEM_NOT_FOUND); 			break;
		case ReturnState::ITEM_NOT_IN_PLAYER_INVENTORY:	error_msg = getTCP_error(TCPErrorCode::ITEM_NOT_IN_INVENTORY);	break;
		case ReturnState::ITEM_NOT_WEAPON:				error_msg = getTCP_error(TCPErrorCode::ITEM_NOT_WEAPON);			break;
		case ReturnState::ENTITY_ALREADY_IN_BATTLE:		error_msg = getTCP_error(TCPErrorCode::ALREADY_IN_COMBAT);		break;
		case ReturnState::ENTITY_NOT_SHOP:				error_msg = getTCP_error(TCPErrorCode::NPC_NOT_SHOP);				break;
		case ReturnState::NO_MONEY:						error_msg = getTCP_error(TCPErrorCode::NO_MONEY);					break;
		case ReturnState::ENTITY_SPARED:				error_msg = getTCP_error(TCPErrorCode::ENTITY_SPARED);			break;
		case ReturnState::ENTITY_DEFEATED:				error_msg = getTCP_error(TCPErrorCode::ENTITY_DEFEATED);		break;
		case ReturnState::INVENTORY_FULL:				error_msg = getTCP_error(TCPErrorCode::INVENTORY_FULL);			break;
		case ReturnState::VALID:						error_msg = "That shoud'nt be an error.";							break;
	}

	session.add_msg_to_buffer(error_msg);
}

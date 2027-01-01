/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   commands_game.cpp                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 09:27:03 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/29 14:01:57 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <string>
# include <tuple>
# include <vector>

# include "server/CommandHandler.hpp"
# include "server/TCPEnumsType.hpp"
# include "server/TCPSession.hpp"
# include "server/TCPEvent.hpp"
# include "server/Logger.hpp"
# include "server/manager/GasterManager.hpp"
# include "protocol/TCPError.hpp"
# include "config/config_messages.h"
# include "config/Enums.hpp"
# include "utils/utils.h"


void	CommandHandler::commandLook(TCPSession& session, std::string& argument) {
	lower_the_string(argument);

	if (argument == "--details") {
		session.add_msg_to_buffer(getTCP_OK_operation(_manager.getRoomData(session.getUsername(), true)));
		return;
	}

	session.add_msg_to_buffer(getTCP_OK_operation(_manager.getRoomData(session.getUsername(), false)));
	return;
}


void	CommandHandler::commandMove(TCPSession& session, std::string& argument) {
	// Lower the argument (case-insensitive)
	lower_the_string(argument);

	// Check if argument is either "NORTH", "SOUTH", "EAST" or "WEST"
	if (argument != direction_to_string(Direction::NORTH) &&
		argument != direction_to_string(Direction::SOUTH) &&
		argument != direction_to_string(Direction::EAST) &&
		argument != direction_to_string(Direction::WEST)) {
			print_server_log_warning(session, ERR_LOG_BAD_DIRECTION);
			session.add_msg_to_buffer(getTCP_error(TCPErrorCode::NO_EXIT));
			return;
		}

	const std::string prev_room = _manager.getPlayerRoom(session.getUsername());

	// Check if player can move
	ReturnState command_state = _manager.movePlayer(session.getUsername(), direction_str_to_enum(argument));
	if (command_state != ReturnState::VALID) {
		sendErrorToUser(session, command_state);
		return;
	}

	// Move player
	session.add_msg_to_buffer(getTCP_OK_operation(okRoom(_manager.getPlayerRoom(session.getUsername()))));

	// Sends message that the player enters or leaves the room
	_evt_handler.tcpRoomEvent(session, prev_room, true);
	_evt_handler.tcpRoomEvent(session, _manager.getPlayerRoom(session.getUsername()), false);

	return;
}


void	CommandHandler::commandWho(TCPSession& session, std::string& argument) {
	std::ignore = argument;
	session.add_msg_to_buffer(getTCP_OK_operation(_manager.getListOfPlayers()));
	return;
}


void	CommandHandler::commandTake(TCPSession& session, std::string& argument) {
	// Lower the argument (case-insensitive)
	lower_the_string(argument);

	// Take item if possible
	std::string	item_type = _evt_handler.getItemType(session, argument);
	ReturnState command_state = _manager.takeItem(session.getUsername(), argument);
	if (command_state != ReturnState::VALID) {
		sendErrorToUser(session, command_state);
		return;
	}

	print_server_log_message(session, logPlayerTook(session.getUsername(), argument));
	session.add_msg_to_buffer(getTCP_OK_operation(okTaken(argument)));
	_evt_handler.tcpItemEvent(session, argument, item_type, true);
	return;
}


void	CommandHandler::commandDrop(TCPSession& session, std::string& argument) {
	// Lower the argument (case-insensitive)
	lower_the_string(argument);

	// Drop item if possible
	std::string	item_type = _evt_handler.getItemType(session, argument);
	ReturnState command_state =_manager.dropItem(session.getUsername(), argument);
	if (command_state != ReturnState::VALID) {
		sendErrorToUser(session, command_state);
		return;
	}

	print_server_log_message(session, logPlayerDropped(session.getUsername(), argument));
	session.add_msg_to_buffer(getTCP_OK_operation(okDropped(argument)));
	_evt_handler.tcpItemEvent(session, argument, item_type, false);
	return;
}


void	CommandHandler::commandInventory(TCPSession& session, std::string& argument) {
	lower_the_string(argument);

	if (argument == "--details") {
		session.add_msg_to_buffer(getTCP_OK_operation(_manager.getPlayerInventory(session.getUsername(), true)));
		return;
	}

	session.add_msg_to_buffer(getTCP_OK_operation(_manager.getPlayerInventory(session.getUsername(), false)));
	return;
}


void	CommandHandler::commandItemStat(TCPSession &session, std::string& argument) {
	lower_the_string(argument);

	if (argument.empty()) {
		session.add_msg_to_buffer(getTCP_error(TCPErrorCode::MISSING_ITEM));
		return;
	}

	bool in_shop = session.getSubSessionState() == SubSessionState::IN_SHOP;

	std::string result = _manager.getItemStat(session.getUsername(), argument, in_shop);
	if (result.empty()) {
		sendErrorToUser(session, ReturnState::ITEM_NOT_FOUND);
		return;
	}
	session.add_msg_to_buffer(getTCP_OK_operation(result));
	return;
}


void	CommandHandler::commandQuests(TCPSession& session, std::string& argument) {
	std::ignore = argument;

	session.add_msg_to_buffer(getTCP_OK_operation(_manager.getPlayerQuests(session.getUsername())));
	return;
}


void	CommandHandler::commandQuestInfo(TCPSession& session, std::string& argument) {
	lower_the_string(argument);

	session.add_msg_to_buffer(getTCP_OK_operation(_manager.getQuestDescription(session.getUsername(), argument)));
	return;
}


void	CommandHandler::commandUseItem(TCPSession& session, std::string& argument) {
	lower_the_string(argument);

	std::string result = _manager.useItem(session.getUsername(), argument);

	if (result == "ITEM NO INVENTORY") {
		session.add_msg_to_buffer((getTCP_error(TCPErrorCode::ITEM_NOT_IN_INVENTORY)));
		return;
	}

	else if (result == "ITEM NO") {
		session.add_msg_to_buffer((getTCP_error(TCPErrorCode::INVALID_ITEM)));
		return;
	}

	else if (result.empty()) {
		session.add_msg_to_buffer((getTCP_error(TCPErrorCode::PLAYER_NOT_FOUND)));
		return;
	}

	session.add_msg_to_buffer(getTCP_OK_operation(result));

	return;
}


void	CommandHandler::commandTalk(TCPSession& session, std::string& argument) {
	lower_the_string(argument);

	TalkResult result = _manager.getDialogue(session.getUsername(), argument);
	if (result.status == TalkStatus::NOT_FOUND) {
		print_server_log_warning(session, ERR_LOG_NPC_NOT_FOUND);
		session.add_msg_to_buffer(getTCP_error(TCPErrorCode::NPC_NOT_FOUND));
		return;
	}
	else if (result.status == TalkStatus::NO_DIALOGUE) {
		print_server_log_warning(session, ERR_LOG_NPC_NO_DIALOGUE);
		session.add_msg_to_buffer(getTCP_error(TCPErrorCode::NPC_NO_DIALOGUE));
		return;
	}
	else if (result.status == TalkStatus::OPEN_SHOP) {
		print_server_log_message(session, SuccessPlayerEnteredShop(session.getUsername(), result.entity_name));
		session.add_msg_to_buffer(getTCP_OK_operation(logEnterShop(result.entity_name)));
		session.add_msg_to_buffer(getTCP_OK_operation(_manager.enterShop(session.getUsername(), result.entity_id)));
		session.setSubSessionState(SubSessionState::IN_SHOP);
		return;
	}

	print_server_log_message(session, logPlayerTalked(session.getUsername(), result.entity_name));
	session.add_msg_to_buffer(getTCP_OK_operation(okTalk(result.entity_name, result.text)));
	return;
}


void	CommandHandler::commandEquip(TCPSession &session, std::string& argument) {
	lower_the_string(argument);

	ReturnState command_state = _manager.equipNewWeapon(session.getUsername(), argument);
	if (command_state == ReturnState::VALID) {
		print_server_log_message(session, logPlayerEquipped(session.getUsername(), argument));
		session.add_msg_to_buffer(getTCP_OK_operation(okEquipped(argument)));
	}
	else
		sendErrorToUser(session, command_state);
	return;
}


void	CommandHandler::commandAttack(TCPSession &session, std::string& argument) {
	lower_the_string(argument);

	if (argument.empty()) {
		print_server_log_warning(session, ERR_LOG_MISSING_NPC);
		session.add_msg_to_buffer(getTCP_error(TCPErrorCode::MISSING_NPC));
		return;
	}

	ReturnState command_state = _manager.isEnemyType(session.getUsername(), argument);
	if (command_state == ReturnState::VALID) {
		session.add_msg_to_buffer(getTCP_OK_operation(_manager.initCombat(session.getUsername())));
		_evt_handler.tcpCombatEvent(session, true);
		commandCombatStatus(session, argument);
		session.setSubSessionState(SubSessionState::IN_COMBAT);
	}
	else
		sendErrorToUser(session, command_state);
	return;
}


void	CommandHandler::commandStatus(TCPSession &session, std::string &argument, bool details) {
	std::ignore = argument;

	session.add_msg_to_buffer(getTCP_OK_operation(_manager.getPlayerStatus(session.getUsername(), details)));
}


void	CommandHandler::commandChat(TCPSession &session, std::string &argument, ChatScope scope) {
	if (argument.empty()) {
		session.add_msg_to_buffer(getTCP_error(TCPErrorCode::EMPTY_CHAT_MESSAGE));
		return;
	}

	std::tuple<std::string, std::vector<std::string>> result = _manager.sendChatMessage(session.getUsername(), argument, scope);

	std::string message = std::get<0>(result);
	std::vector<std::string> player_list = std::get<1>(result);

	ChatMessages chat_message;
	chat_message.message = message;
	chat_message.player_list = player_list;

	_chat_messages.push_back(chat_message);
}


void	CommandHandler::commandGroupCreate(TCPSession &session, std::string &argument) {
	GroupResultReturn result = _manager.createGroup(session.getUsername(), argument);

	if (result.result == GroupReturn::PLAYER_NO_EXIST) {
		session.add_msg_to_buffer(getTCP_error(TCPErrorCode::PLAYER_NOT_FOUND));
		return;
	}

	if (result.result == GroupReturn::IN_GROUP) {
		session.add_msg_to_buffer(getTCP_error(TCPErrorCode::IN_A_GROUP));
		return;
	}

	if (result.result == GroupReturn::GROUP_NAME_TAKEN) {
		session.add_msg_to_buffer(getTCP_error(TCPErrorCode::GROUP_NAME_TAKEN));
		return;
	}

	session.add_msg_to_buffer(getTCP_OK_operation(result.success_msg));

	return;
}


void	CommandHandler::commandGroupInvite(TCPSession &session, std::string &argument) {
	if (argument.empty()) {
		session.add_msg_to_buffer(getTCP_error(TCPErrorCode::MISSING_USERNAME));
		return;
	}

	GroupResultReturn result = _manager.inviteToGroup(session.getUsername(), argument);

	if (result.result == GroupReturn::PLAYER_NO_EXIST) {
		session.add_msg_to_buffer(getTCP_error(TCPErrorCode::PLAYER_NOT_FOUND));
		return;
	}

	if (result.result == GroupReturn::NOT_IN_GROUP) {
		session.add_msg_to_buffer(getTCP_error(TCPErrorCode::NOT_IN_GROUP));
		return;
	}

	if (result.result == GroupReturn::PLAYER_INVITED_IN_A_GROUP) {
		session.add_msg_to_buffer(getTCP_error(TCPErrorCode::ALREADY_IN_GROUP));
		return;
	}

	if (result.result == GroupReturn::ALREADY_INVITED) {
		session.add_msg_to_buffer(getTCP_error(TCPErrorCode::ALREADY_INVITED));
		return;
	}

	if (result.result == GroupReturn::NOT_LEADER) {
		session.add_msg_to_buffer(getTCP_error(TCPErrorCode::NOT_GROUP_LEADER));
		return;
	}

	session.add_msg_to_buffer(getTCP_OK_operation(result.success_msg));

	_evt_handler.tcpGroupEvent(session, GroupEventType::INVITE, result.members_list, argument);

	return;
}


void	CommandHandler::commandGroupJoin(TCPSession &session, std::string &argument) {
	std::ignore = argument;

	GroupResultReturn result = _manager.joinGroup(session.getUsername());

	if (result.result == GroupReturn::IN_GROUP) {
		session.add_msg_to_buffer(getTCP_error(TCPErrorCode::IN_A_GROUP));
		return;
	}

	if (result.result == GroupReturn::NO_INVITATION) {
		session.add_msg_to_buffer(getTCP_error(TCPErrorCode::NO_GROUP_INVITATION));
		return;
	}

	session.add_msg_to_buffer(getTCP_OK_operation(result.success_msg));

	_evt_handler.tcpGroupEvent(session, GroupEventType::JOIN, result.members_list);

	return;
}


void	CommandHandler::commandGroupLeave(TCPSession &session, std::string &argument) {
	std::ignore = argument;

	GroupResultReturn result = _manager.leaveGroup(session.getUsername());

	if (result.result == GroupReturn::PLAYER_NO_EXIST) {
		session.add_msg_to_buffer(getTCP_error(TCPErrorCode::PLAYER_NOT_FOUND));
		return;
	}

	if (result.result == GroupReturn::NOT_IN_GROUP) {
		session.add_msg_to_buffer(getTCP_error(TCPErrorCode::NOT_IN_GROUP));
		return;
	}

	session.add_msg_to_buffer(getTCP_OK_operation(result.success_msg));

	_evt_handler.tcpGroupEvent(session, GroupEventType::LEAVE, result.members_list);

	return;
}


void	CommandHandler::commandGroupInfo(TCPSession &session, std::string &argument) {
	std::ignore = argument;

	GroupResultReturn result = _manager.infoGroup(session.getUsername());

	if (result.result == GroupReturn::PLAYER_NO_EXIST) {
		session.add_msg_to_buffer(getTCP_error(TCPErrorCode::PLAYER_NOT_FOUND));
		return;
	}

	if (result.result == GroupReturn::NOT_IN_GROUP) {
		session.add_msg_to_buffer(getTCP_error(TCPErrorCode::NOT_IN_GROUP));
		return;
	}

	session.add_msg_to_buffer(getTCP_OK_operation(result.success_msg));

	return;
}


// FOR GUI : show the money
void	CommandHandler::commandGUIShowMoney(TCPSession &session, std::string &argument) {
	std::ignore = argument;

	session.add_msg_to_buffer(_manager.getPlayerMoneyForGUI(session.getUsername()));
}


// FOR GUI : disable the enter waiting command during a battle
void	CommandHandler::commandGUIMinigamePause(TCPSession &session, std::string &argument) {
	lower_the_string(argument);

	if (argument != "on" && argument != "off") {
		session.add_msg_to_buffer(getTCP_OK_operation(helpMinigamePauseCommand));
		return;
	}

	bool new_state = argument == "on";
	_manager.setMinigamePause(session.getUsername(), new_state);
	session.add_msg_to_buffer(getTCP_OK_operation(new_state ? MINIGAME_PAUSE_ON : MINIGAME_PAUSE_OFF));
}


void	CommandHandler::commandHelpGame(TCPSession &session, std::string &argument) {
	// No argument: show the general list
	if (argument.empty()) {
		session.add_msg_to_buffer(getTCP_OK_operation(okHelpGameCommand));
		return;
	}

	captalize_the_string(argument);

	// Unknown command: show the general list
	GameCommand	help_cmd;
	if (!parseGameCommand(argument, help_cmd)) {
		session.add_msg_to_buffer(getTCP_OK_operation(okHelpGameCommand));
		return;
	}

	switch (help_cmd) {
		case GameCommand::LOOK:			session.add_msg_to_buffer(getTCP_OK_operation(helpLookCommand));		break;
		case GameCommand::MOVE:			session.add_msg_to_buffer(getTCP_OK_operation(helpMoveCommand));		break;
		case GameCommand::CHAT_GLOBAL:	session.add_msg_to_buffer(getTCP_OK_operation(helpChatCommand));		break;
		case GameCommand::CHAT_GROUP:	session.add_msg_to_buffer(getTCP_OK_operation(helpChatCommand));		break;
		case GameCommand::CHAT_ROOM:	session.add_msg_to_buffer(getTCP_OK_operation(helpChatCommand));		break;
		case GameCommand::WHO:			session.add_msg_to_buffer(getTCP_OK_operation(helpWhoCommand));			break;
		case GameCommand::GROUP_CREATE:	session.add_msg_to_buffer(getTCP_OK_operation(helpGroupCreateCommand));	break;
		case GameCommand::GROUP_INVITE:	session.add_msg_to_buffer(getTCP_OK_operation(helpGroupInviteCommand));	break;
		case GameCommand::GROUP_JOIN:	session.add_msg_to_buffer(getTCP_OK_operation(helpGroupJoinCommand));	break;
		case GameCommand::GROUP_LEAVE:	session.add_msg_to_buffer(getTCP_OK_operation(helpGroupLeaveCommand));	break;
		case GameCommand::GROUP_INFO:	session.add_msg_to_buffer(getTCP_OK_operation(helpGroupInfoCommand));	break;
		case GameCommand::USE_ITEM:		session.add_msg_to_buffer(getTCP_OK_operation(helpUseItemCommand));		break;
		case GameCommand::TAKE:			session.add_msg_to_buffer(getTCP_OK_operation(helpTakeCommand));		break;
		case GameCommand::DROP:			session.add_msg_to_buffer(getTCP_OK_operation(helpDropCommand));		break;
		case GameCommand::INVENTORY:	session.add_msg_to_buffer(getTCP_OK_operation(helpInventoryCommand));	break;
		case GameCommand::TALK:			session.add_msg_to_buffer(getTCP_OK_operation(helpTalkCommand));		break;
		case GameCommand::ATTACK:		session.add_msg_to_buffer(getTCP_OK_operation(helpAttackCommand));		break;
		case GameCommand::STATUS:		session.add_msg_to_buffer(getTCP_OK_operation(helpStatusCommand));		break;
		case GameCommand::QUEST:		session.add_msg_to_buffer(getTCP_OK_operation(helpQuestCommand));		break;
		case GameCommand::QUESTS:		session.add_msg_to_buffer(getTCP_OK_operation(helpQuestsCommand));		break;
		case GameCommand::EQUIP:		session.add_msg_to_buffer(getTCP_OK_operation(helpEquipCommand));		break;
		case GameCommand::ITEM_INFO:	session.add_msg_to_buffer(getTCP_OK_operation(helpInfoItemCommand));	break;
		case GameCommand::HELP:			session.add_msg_to_buffer(getTCP_OK_operation(helpHelpCommand));		break;
		case GameCommand::QUIT:			session.add_msg_to_buffer(getTCP_OK_operation(helpQuitCommand));		break;
		// gui commands
		case GameCommand::SHOWMYMONEYPLS:	break;
		case GameCommand::MINIGAME_PAUSE:	session.add_msg_to_buffer(getTCP_OK_operation(helpMinigamePauseCommand));	break;
	}
	return;
}

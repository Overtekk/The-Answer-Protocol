/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command_parsing.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 16:19:49 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/29 14:00:42 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <string>
# include <unordered_map>
# include <cstddef>
# include <cctype>
# include <tuple>

# include "server/CommandHandler.hpp"
# include "server/TCPEnumsType.hpp"
# include "config/Enums.hpp"
# include "config/config_messages.h"


# define IGNORED_CHARS	" \t\r\n"


// =========
// = UTILS =
// =========
std::string								CommandHandler::clean_line(const std::string& raw_line) {
	std::string	ignored_chars = IGNORED_CHARS;

	size_t	begin_index = 0;
	size_t	end_index = 0;
	begin_index = raw_line.find_first_not_of(ignored_chars);
	if (begin_index == std::string::npos) {
		return "";
	}

	end_index = raw_line.find_last_not_of(ignored_chars);

	std::string cleaned_output = raw_line.substr(begin_index, (end_index - begin_index + 1));

	return cleaned_output;
}


// * Remove the last word of 'text' and return it. *
std::string								CommandHandler::pop_last_word(std::string& text) {
	size_t	index = text.find_last_of(' ');
	if (index == std::string::npos) {
		std::string word = text;
		text.clear();
		return word;
	}

	std::string word = text.substr(index + 1);
	text = clean_line(text.substr(0, index));
	return word;
}


// * Convert a quantity, return 0 if it is not a number from 1 to 'max_value'. *
int										CommandHandler::parse_quantity(const std::string& text, int max_value) {
	int value = 0;

	for (char c : text) {
		if (!std::isdigit(static_cast<unsigned char>(c)))
			return 0;
		value = value * 10 + (c - '0');
		// Checked at each digit so a huge number can't overflow the int
		if (value > max_value)
			return 0;
	}

	return value;
}


std::tuple<std::string, std::string>	CommandHandler::extract_command_and_args(std::string& raw_cmd) {
	// Substring the argument from the command (ex: "'CONNECT' + 'KRIS'")
	std::string command = raw_cmd;
	std::string argument = "";

	// Find the first word (will be the command)
	size_t	index_arg = raw_cmd.find_first_of(' ');
	if (index_arg != std::string::npos) {
		// Extract the command
		command = raw_cmd.substr(0, index_arg);
		// Extract the argument
		argument = clean_line(raw_cmd.substr(index_arg + 1));
	}

	// Capitalize the command
	for (char& c : command) {
		c = std::toupper(static_cast<unsigned char>(c));
	}

	return std::make_tuple(command, argument);
}


// ===========
// = PARSING =
// ===========
bool	CommandHandler::parseHandshakeCommand(const std::string& cmd_str, HandshakeCommand& cmd) {
    static const std::unordered_map<std::string, HandshakeCommand> handshake_map = {
        {"CONNECT",	HandshakeCommand::CONNECT},
        {"QUIT",	HandshakeCommand::QUIT},
		{"HELP",	HandshakeCommand::HELP}
    };

    auto it = handshake_map.find(cmd_str);
    if (it == handshake_map.end()) {
        return false;
    }

    cmd = it->second;
    return true;
}


bool	CommandHandler::parseGameCommand(const std::string& cmd_str, GameCommand& cmd) {
	static const std::unordered_map<std::string, GameCommand> game_map = {
		{"LOOK",				GameCommand::LOOK},
		{"MOVE",				GameCommand::MOVE},
		{"QUIT",				GameCommand::QUIT},
		{"CHAT GLOBAL",			GameCommand::CHAT_GLOBAL},
		{"CHAT ROOM",			GameCommand::CHAT_ROOM},
		{"CHAT GROUP",			GameCommand::CHAT_GROUP},
		{"WHO",					GameCommand::WHO},
		{"GROUP CREATE",		GameCommand::GROUP_CREATE},
		{"GROUP INVITE",		GameCommand::GROUP_INVITE},
		{"GROUP JOIN",			GameCommand::GROUP_JOIN},
		{"GROUP LEAVE",		GameCommand::GROUP_LEAVE},
		{"GROUP INFO",			GameCommand::GROUP_INFO},
		{"TAKE",				GameCommand::TAKE},
		{"DROP",				GameCommand::DROP},
		{"INVENTORY",			GameCommand::INVENTORY},
		{"USE ITEM",			GameCommand::USE_ITEM},
		{"TALK",				GameCommand::TALK},
		{"ATTACK",				GameCommand::ATTACK},
		{"STATUS",				GameCommand::STATUS},
		{"QUEST",				GameCommand::QUEST},
		{"QUESTS",				GameCommand::QUESTS},
		{"EQUIP",				GameCommand::EQUIP},
		{"SHOWMYMONEYPLS",		GameCommand::SHOWMYMONEYPLS},
		{"MINIGAMEPAUSE",		GameCommand::MINIGAME_PAUSE},
		{"ITEM INFO",			GameCommand::ITEM_INFO},
		{"HELP",				GameCommand::HELP}
	};

	auto it = game_map.find(cmd_str);
	if (it == game_map.end()) {
		return false;
	}

	cmd = it->second;
	return true;
}


bool	CommandHandler::parseCombatCommand(const std::string& cmd_str, CombatCommand& cmd) {
	static const std::unordered_map<std::string, CombatCommand> combat_map = {
		{"ATTACK",	CombatCommand::ATTACK},
		{"ACT",		CombatCommand::ACT},
		{"ITEM",	CombatCommand::ITEM},
		{"FLEE",	CombatCommand::FLEE},
		{"SPARE",	CombatCommand::SPARE},
		{"STATUS",	CombatCommand::STATUS},
		{"HELP",	CombatCommand::HELP}
	};

	auto it = combat_map.find(cmd_str);
	if (it == combat_map.end()) {
		return false;
	}

	cmd = it->second;
	return true;
}


// arrows of the player during a mini game
bool	CommandHandler::parseMinigameMove(const std::string& cmd_str, Direction& direction) {
	static const std::unordered_map<std::string, Direction> move_map = {
		{UP_CMD,	Direction::NORTH},
		{DOWN_CMD,	Direction::SOUTH},
		{LEFT_CMD,	Direction::WEST},
		{RIGHT_CMD,	Direction::EAST}
	};

	auto it = move_map.find(cmd_str);
	if (it == move_map.end()) {
		return false;
	}

	direction = it->second;
	return true;
}


bool	CommandHandler::parseShopCommand(const std::string& cmd_str, ShopCommand& cmd) {
	static const std::unordered_map<std::string, ShopCommand> shop_map = {
		{"ITEMS",		ShopCommand::ITEMS},
		{"ITEM INFO",	ShopCommand::ITEM_INFO},
		{"INVENTORY",	ShopCommand::INVENTORY},
		{"BUY",			ShopCommand::BUY},
		{"QUIT",		ShopCommand::QUIT},
		{"HELP",		ShopCommand::HELP},
	};

	auto it = shop_map.find(cmd_str);
	if (it == shop_map.end()) {
		return false;
	}

	cmd = it->second;
	return true;
}


bool	CommandHandler::parseUsernameLoggingCommand(const std::string& cmd_str, UsernameLoggingCommand& cmd) {
    static const std::unordered_map<std::string, UsernameLoggingCommand> command_map = {
        {"CHANGE",	UsernameLoggingCommand::CHANGE},
        {"KEEP",	UsernameLoggingCommand::KEEP},
		{"DELETE",	UsernameLoggingCommand::DELETE},
		{"QUIT",	UsernameLoggingCommand::QUIT},
		{"HELP",	UsernameLoggingCommand::HELP}
    };

    auto it = command_map.find(cmd_str);
    if (it == command_map.end()) {
        return false;
    }

    cmd = it->second;
    return true;
}


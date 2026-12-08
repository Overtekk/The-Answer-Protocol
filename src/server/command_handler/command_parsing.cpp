/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command_parsing.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 16:19:49 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/08 16:24:33 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <string>
# include <unordered_map>

# include "server/CommandHandler.hpp"
# include "server/TCP_EnumsType.hpp"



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
		{"TAKE",				GameCommand::TAKE},
		{"DROP",				GameCommand::DROP},
		{"INVENTORY",			GameCommand::INVENTORY},
		{"TALK",				GameCommand::TALK},
		{"ATTACK",				GameCommand::ATTACK},
		{"STATUS",				GameCommand::STATUS},
		{"QUEST",				GameCommand::QUEST},
		{"QUESTS",				GameCommand::QUESTS},
		{"EQUIP",				GameCommand::EQUIP},
		{"SHOWMYMONEYPLS",		GameCommand::SHOWMYMONEYPLS},
		{"ITEM_INFO",			GameCommand::ITEM_INFO},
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


bool	CommandHandler::parseShopCommand(const std::string& cmd_str, ShopCommand& cmd) {
	static const std::unordered_map<std::string, ShopCommand> shop_map = {
		{"ITEMS",		ShopCommand::ITEMS},
		{"ITEM_INFO",	ShopCommand::ITEM_INFO},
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


/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cli_mode.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 12:31:36 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/29 14:04:13 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <string>
# include <vector>

# include "linenoise.h"
# include "cli/cli.hpp"
# include "config/config_messages.h"


static const std::vector<std::string>	LOGIN_COMMANDS = {
	"connect", "keep", "delete", "change",
	"help", "quit"
};


static const std::vector<std::string>	GAME_COMMANDS = {
	"look", "who", "take", "drop", "inventory", "talk", "attack", "status", "quest", "quests", "equip", "item", "item info",	// game
	"move", "move north", "move south", "move east", "move west",	// move
	"group", "group create", "group invite", "group join", "group leave",	// group
	"chat", "chat global", "chat room", "chat group",	// chat
	"help", "quit"
};


static const std::vector<std::string>	COMBAT_COMMANDS = {
	"attack", "act", "item", "flee", "spare", "status", "help",
	"act check" // act
};


static const std::vector<std::string>	SHOP_COMMANDS = {
	"items", "item", "item info", "inventory", "buy",
	"help", "quit"
};


enum class ClientMode {LOGIN, GAME, COMBAT, SHOP};
static ClientMode client_mode = ClientMode::LOGIN;

static bool key_mode = false;
static bool waiting_ready = false;


// ==========
// = PUBLIC =
// ==========
bool	is_key_mode() {
	return key_mode;
}


bool	is_waiting_ready() {
	return waiting_ready;
}


void	stop_waiting_ready() {
	waiting_ready = false;
}


// auto complete a line
void	complete_command(const char* buf, linenoiseCompletions* completions) {
	std::string input = buf;
	if (input.empty())
		return;

	const std::vector<std::string>* list = &GAME_COMMANDS;

	if (client_mode == ClientMode::LOGIN)
		list = &LOGIN_COMMANDS;

	else if (client_mode == ClientMode::COMBAT)
		list = &COMBAT_COMMANDS;

	else if (client_mode == ClientMode::SHOP)
		list = &SHOP_COMMANDS;

	for (const std::string& command : *list) {
		// check space (user input and command)
		if (input.find(' ') == std::string::npos && command.find(' ') != std::string::npos)
			continue;

		// if command start with the input of the client
		if (command.rfind(input, 0) == 0)
			linenoiseAddCompletion(completions, command.c_str());
	}
}


// guess the client mode from the lines sent by the server
void	update_mode(const std::string& line) {
	if (line == "OK " SERVER_OK_CONNECTED)
		client_mode = ClientMode::GAME;

	else if (line.rfind("OK { YOU:", 0) == 0)
		client_mode = ClientMode::COMBAT;

	else if (line == "OK " ACT_COMBAT_WON || line == "OK " ACT_COMBAT_LOSE || line == "OK " ACT_SUCCESS_FLEE || line == "OK " ACT_SUCCESS_SPARE)
		client_mode = ClientMode::GAME;

	// the shop name changes, so only check the beginning of the line
	else if (line.rfind("OK You've entered - ", 0) == 0)
		client_mode = ClientMode::SHOP;

	else if (line == "OK " COMBAT_MINIGAME_START || line == "OK " MAUSE_GAME_START)
		key_mode = true;
	else if (line == "OK " COMBAT_MINIGAME_END)
		key_mode = false;

	else if (line == "OK " COMBAT_PRESS_ENTER)
		waiting_ready = true;

	else if (line == "OK " logLeaveShop)
		client_mode = ClientMode::GAME;
}

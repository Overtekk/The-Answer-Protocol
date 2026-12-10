/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cli_main.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/14 12:14:07 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/10 10:15:31 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <cctype>
# include <cstddef>
# include <ostream>
# include <poll.h>
# include <csignal>
# include <iostream>
# include <string.h>
# include <string>
# include <unistd.h>
# include <vector>

# include "linenoise.h"
# include "server/TCPSocket.hpp"
# include "config/config_messages.h"
# include "utils/common.h"
# include "utils/colored_text.h"
# include "utils/utils.h"


# define MAX_BUFFER_SIZE 1024
# define NEW_LINE	"\r\n"


static const std::vector<std::string>	CLEAR_COMMANDS = {
	"connect ",
	"keep",
	"delete",
	"change ",
	"move ",
	"attack ",
	"talk ",
	"flee",
	"spare",
	"attack",
	"act "
};


static const std::vector<std::string>	LOGIN_COMMANDS = {
	"connect", "keep", "delete", "change",
	"help", "quit"
};


static const std::vector<std::string>	GAME_COMMANDS = {
	"look", "who", "take", "drop", "inventory", "talk", "attack", "status", "quest", "quests", "equip", "item_info",	// game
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
	"items", "item_info", "inventory", "buy",
	"help", "quit"
};

enum class ClientMode {LOGIN, GAME, COMBAT, SHOP};
static ClientMode client_mode = ClientMode::LOGIN;

static bool key_mode = false;
static bool frame_on_screen = false;


static volatile sig_atomic_t cli_quit = 0;
void on_sigint(int) { cli_quit = 1; }


static std::string translate(const std::string &input){
	size_t start = input.find_first_not_of(" \t\r");
	size_t end = input.find_last_not_of(" \t\r");

	if (start == std::string::npos)
		return "";

	return input.substr(start, end - start + 1);
}


// highligt only the choosen word
static void	highlight(std::string& text, const std::string& word, const std::string& color) {
	size_t pos = text.find(word);

	while (pos != std::string::npos) {
		text.replace(pos, word.size(), color + word + RESET);
		pos = text.find(word, pos + color.size() + word.size());
	}
}


// color a text that end and start with ~
static void	color_marked(std::string& text, bool use_color) {
	size_t start = text.find('~');

	while (start != std::string::npos) {
		size_t end = text.find('~', start + 1);
		if (end == std::string::npos)
			break;

		text.replace(end, 1, use_color ? RESET : "");
		text.replace(start, 1, use_color ? BYEL : "");

		start = text.find('~', start);
	}
}


// clear the screen
static void	clear_screen() {
	if (isatty(STDOUT_FILENO))
		std::cout << "\033[2J\033[H" << std::flush;
}


// clear the screen when this word are encounted
static bool should_clear(const std::string& line) {
	std::string line_c = line;

	for (char& c : line_c)
		c = std::tolower(static_cast<unsigned char>(c));

	for (const std::string& command : CLEAR_COMMANDS) {
		if (line_c.rfind(command, 0) == 0)
			return true;
		}
	return false;
}


// Print a line sent by the server: "[Server]" in blue, "OK" in green, "ERR 000 ERR_CODE" in red, the rest in white.
// An empty line stays an empty line (without the "[Server]" tag).
static void print_server_line(const std::string &line) {
	// mini game
	if (key_mode && line.rfind("OK [", 0) == 0 && isatty(STDOUT_FILENO)) {
		std::cout << "\r\033[K";
		std::cout << line.substr(3);
		frame_on_screen = true;
		return;
	}

	if (frame_on_screen && line.empty())
		return;

	if (frame_on_screen) {
		std::cout << NEW_LINE;
		frame_on_screen = false;
	}

	if (line.empty()) {
		std::cout << NEW_LINE;
		return;
	}

	// No color if the output is redirected to a file or a pipe
	bool use_color = isatty(STDOUT_FILENO);
	std::string blue = use_color ? BLU : "";
	std::string green = use_color ? GRN : "";
	std::string red = use_color ? RED : "";
	std::string cyan = use_color ? CYN : "";
	std::string reset = use_color ? RESET : "";

	// Show server
	std::cout << blue << "[Server]" << reset << " ";

	std::string text = line;
	if (use_color) {
		highlight(text, "LEFT", MRED);
		highlight(text, "RIGHT", MRED);
		highlight(text, "dodge right", BRED);
		highlight(text, "dodge left", BRED);
		highlight(text, "Answer with \"act 1/2/3\"", RED);
	}
	color_marked(text, use_color);

	if (line.rfind("OK", 0) == 0 && (line.size() == 2 || line[2] == ' ')) {
		std::cout << green << "OK" << reset << text.substr(2);
	}
	else if (line.rfind("ERR ", 0) == 0) {
		// "ERR 404 ROOM_NOT_FOUND : description": only the code part is red
		size_t end = line.find(" : ");
		if (end == std::string::npos)
			end = line.size();
		std::cout << red << line.substr(0, end) << reset << line.substr(end);
	}
	else if (line.rfind("EVT", 0) == 0) {
		std::cout << cyan << line << reset;
	}
	else {
		std::cout << text;
	}
	std::cout << NEW_LINE;
}


static bool send_line(int fd, std::string line){
	line += '\n';
	size_t off = 0;

	while (off < line.size()){
		ssize_t n = send(fd, line.c_str() + off, line.size() - off, MSG_NOSIGNAL);
		if (n <= 0)
			return false;

		off += n;
	}
	return true;
}


// translate and send one line typed by the user; false if the send failed
static bool	handle_line(int fd, const std::string& input, bool& quit, bool& clean_on_ok) {
	std::string line = translate(input);
	if (line == QUIT_CMD)
		quit = true;

	clean_on_ok = should_clear(line);
	return send_line(fd, line);
}


// auto complete a line
static void	complete_command(const char* buf, linenoiseCompletions* completions) {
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
static void	update_mode(const std::string& line) {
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

	else if (line == "OK " logLeaveShop)
		client_mode = ClientMode::GAME;
}


int main(int argc, char** argv) {
	// Connect the client to the server
	int	client_fd = connect_client_to_tcp(argc, argv);
	if (client_fd == -1) {
		return 1;
	}
	// Handles the signal
	signal(SIGINT, on_sigint);

	bool connect = true;
	bool quit = false;
	bool clean_on_ok = false;

	TCPSocket client_socket(client_fd);
	std::string buff;
	struct pollfd fds[2] = { {STDIN_FILENO, POLLIN, 0}, {client_fd, POLLIN, 0} };

	// get the terminal in "edition mode" (with linenoise)
	struct linenoiseState edit_state;
	char buffer_actual_line[MAX_BUFFER_SIZE];

	// boolean to check if client is human (terminal with linenoise if so)
	bool interactive = isatty(STDIN_FILENO);
	std::string input_buff;

	if (interactive && linenoiseEditStart(&edit_state, STDIN_FILENO, STDOUT_FILENO, buffer_actual_line, MAX_BUFFER_SIZE, "> ") == -1) {
		print_error("Error initializing linenoise");
		return 1;
	}

	// tab logic
	linenoiseSetCompletionCallback(complete_command);

	// Loop of the client/server communication
	while (!cli_quit) {
		if (poll(fds, 2, -1) < 0){ if (cli_quit) break; continue; }

		// Checks what the server sends
		if (fds[1].revents & (POLLIN | POLLHUP)){
			char tmp[MAX_BUFFER_SIZE];
			ssize_t socket_response = client_socket.receiveData(tmp, sizeof tmp);

			if (socket_response <= 0){
				if (interactive)
					linenoiseHide(&edit_state);
				std::cout << CONNEXION_CLOSED;
				connect = false;
				break;
			}

			buff.append(tmp, socket_response);

			size_t pos;
			// hide the current line
			if (interactive && !key_mode)
				linenoiseHide(&edit_state);
			while ((pos = buff.find('\n')) != std::string::npos) {
				std::string line = buff.substr(0, pos);
				buff.erase(0, pos + 1);

				if (clean_on_ok && !line.empty()) {
					if (line.rfind("OK", 0) == 0)
						clear_screen();
					clean_on_ok = false;
				}

				update_mode(line);
				print_server_line(line);

				if (line == CONNEXION_FAREWELL){
					connect = false;
					goto finish;
				}
			}

			// empty the line and show the user line
			std::cout << std::flush;
			if (interactive && !key_mode)
				linenoiseShow(&edit_state);
		}

		// combat mini game (read space)
		if (interactive && key_mode && (fds[0].revents & POLLIN)) {
			char c;

			int read_result = read(STDIN_FILENO, &c, 1);
			// read failed
			if (read_result <= 0)
				break;
			// ctrl + c
			if (c == 3)
				break;

			if (c == ' ') {
				bool send_result = send_line(client_fd, SPACE_CMD);
				if (!send_result) {
					connect = false;
					break;
				}
			}
		}

		// Checks what the client sends
		else if (interactive && (fds[0].revents & POLLIN)){
			// get the line
			char* read_state = linenoiseEditFeed(&edit_state);

			// ctrl + c or ctrl + d
			if (read_state == nullptr)
				break;

			// line is complete
			if (read_state != linenoiseEditMore) {
				linenoiseEditStop(&edit_state);

				// get a copy of the string and free the ptr
				std::string line_copy = read_state;
				linenoiseFree(read_state);

				// line not empty, store it to the history
				if (!line_copy.empty())
					linenoiseHistoryAdd(line_copy.c_str());

				// get the command
				if (!handle_line(client_fd, line_copy, quit, clean_on_ok)){
					connect = false;
					break;
				}

				// continue the editing
				int linenoiseresult = linenoiseEditStart(&edit_state, STDIN_FILENO, STDOUT_FILENO, buffer_actual_line, MAX_BUFFER_SIZE, "> ");
				if (linenoiseresult == -1) {
					print_error("Error reading line with linenoise");
					return 1;
				}
			}
		}

		// read the line without linenoise
		else if (!interactive && (fds[0].revents & (POLLIN | POLLHUP))){
			char tmp[MAX_BUFFER_SIZE];
			ssize_t n = read(STDIN_FILENO, tmp, sizeof tmp);

			// end of the input: ask the server to close, then stop watching stdin
			if (n <= 0){
				if (!quit)
					send_line(client_fd, QUIT_CMD);
				quit = true;
				fds[0].fd = -1;
				continue;
			}

			input_buff.append(tmp, n);
			size_t pos;
			while ((pos = input_buff.find('\n')) != std::string::npos) {
				std::string line = input_buff.substr(0, pos);
				input_buff.erase(0, pos + 1);

				if (!handle_line(client_fd, line, quit, clean_on_ok)){
					connect = false;
					goto finish;
				}
			}
		}

	}

	finish:

	if (interactive)
		linenoiseEditStop(&edit_state);

	if (connect && !quit)
		send_line(client_fd, QUIT_CMD);

	close(client_fd);

	return 0;
}

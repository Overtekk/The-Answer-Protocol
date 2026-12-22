/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cli_main.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/14 12:14:07 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/21 15:30:10 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <cstddef>
# include <poll.h>
# include <csignal>
# include <iostream>
# include <string>
# include <unistd.h>

# include "linenoise.h"
# include "cli/cli.hpp"
# include "server/TCPSocket.hpp"
# include "config/config_messages.h"
# include "utils/common.h"
# include "utils/utils.h"


# define MAX_BUFFER_SIZE 1024
# define MAX_KEYS_SIZE 32
# define CTRL_C_KEY '\003'


static volatile sig_atomic_t cli_quit = 0;
void on_sigint(int) { cli_quit = 1; }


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

	// check if everything works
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
			if (interactive && !is_key_mode())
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
			if (interactive && !is_key_mode())
				linenoiseShow(&edit_state);
		}

		// combat mini game (read space and arrows)
		if (interactive && is_key_mode() && (fds[0].revents & POLLIN)) {
			char tmp[MAX_KEYS_SIZE];

			// an arrow is 3 characters, so read them all at the same time
			ssize_t read_result = read(STDIN_FILENO, tmp, sizeof tmp);
			// read failed
			if (read_result <= 0)
				break;

			std::string keys(tmp, read_result);
			// ctrl + c
			if (keys.find(CTRL_C_KEY) != std::string::npos)
				break;

			for (const std::string& command : keys_to_commands(keys)) {
				if (!send_line(client_fd, command)) {
					connect = false;
					goto finish;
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

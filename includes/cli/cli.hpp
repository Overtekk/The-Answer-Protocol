/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cli.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 12:30:00 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/29 14:04:59 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

# include <string>
# include <vector>

# include "linenoise.h"


// --- DISPLAY (cli_display.cpp) ---

// * Print a line sent by the server, with colors. *
void	print_server_line(const std::string& line);

// * Clear the terminal (does nothing if the output is not a terminal). *
void	clear_screen();


// --- MODE (cli_mode.cpp) ---

// * Guess the client mode from a line sent by the server. *
void	update_mode(const std::string& line);

// * True while a mini game is running: keys are read one by one. *
bool	is_key_mode();
bool	is_waiting_ready();
void	stop_waiting_ready();

// * Tab completion, called by linenoise. *
void	complete_command(const char* buf, linenoiseCompletions* completions);


// --- INPUT (cli_input.cpp) ---

// * Send one line to the server. False if the send failed. *
bool	send_line(int fd, std::string line);

// * Convert the keys pressed during a mini game to commands (space and arrows). *
std::vector<std::string>	keys_to_commands(const std::string& keys);

// * Translate and send one line typed by the user. False if the send failed. *
bool	handle_line(int fd, const std::string& input, bool& quit, bool& clean_on_ok);

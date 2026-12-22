/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cli_display.cpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 12:31:26 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/21 15:30:58 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <cstddef>
# include <iostream>
# include <string>
# include <unistd.h>

# include "cli/cli.hpp"
# include "config/config_messages.h"
# include "utils/colored_text.h"


# define NEW_LINE	"\r\n"


// true when the last thing printed is an animation frame (cursor still on its line)
static bool frame_on_screen = false;
// number of lines of this frame (more than 1 for a grid)
static int frame_height = 1;


// ==========
// = HELPER =
// ==========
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


// draw a frame over the previous one. A grid is cut in several lines
static void	print_frame(std::string frame) {
	// go back to the first line of the previous frame
	if (frame_on_screen && frame_height > 1)
		std::cout << "\033[" << frame_height - 1 << "A";

	const std::string separator = GRID_ROW_SEPARATOR;
	size_t pos = frame.find(separator);

	// remove the "[ " and " ]" around a grid
	if (pos != std::string::npos) {
		frame = frame.substr(2, frame.size() - 4);
		pos = frame.find(separator);
	}

	frame_height = 1;
	while (pos != std::string::npos) {
		std::cout << "\r\033[K" << frame.substr(0, pos) << NEW_LINE;
		frame.erase(0, pos + separator.size());
		frame_height++;
		pos = frame.find(separator);
	}

	std::cout << "\r\033[K" << frame;
	frame_on_screen = true;
}


// ==========
// = PUBLIC =
// ==========
// clear the screen
void	clear_screen() {
	if (isatty(STDOUT_FILENO))
		std::cout << "\033[2J\033[H" << std::flush;
}


// Print a line sent by the server: "[Server]" in blue, "OK" in green, "ERR 000 ERR_CODE" in red, the rest in white.
// An empty line stays an empty line (without the "[Server]" tag).
void	print_server_line(const std::string &line) {
	// mini game
	if (is_key_mode() && line.rfind("OK [", 0) == 0 && isatty(STDOUT_FILENO)) {
		print_frame(line.substr(3));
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
		highlight(text, "[SPACE]", MRED);
		highlight(text, "dodge right", BRED);
		highlight(text, "dodge left", BRED);
		highlight(text, "Answer with \"ACT [number]\"", RED);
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

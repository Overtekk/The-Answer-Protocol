/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cli_input.cpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 12:31:45 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/10 12:36:13 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <cctype>
# include <cstddef>
# include <string>
# include <sys/socket.h>
# include <sys/types.h>
# include <vector>

# include "cli/cli.hpp"
# include "config/config_messages.h"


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


// ==========
// = HELPER =
// ==========
// remove the spaces around the line
static std::string	translate(const std::string &input) {
	size_t start = input.find_first_not_of(" \t\r");
	size_t end = input.find_last_not_of(" \t\r");

	if (start == std::string::npos)
		return "";

	return input.substr(start, end - start + 1);
}


// clear the screen when this word are encounted
static bool	should_clear(const std::string& line) {
	std::string line_c = line;

	for (char& c : line_c)
		c = std::tolower(static_cast<unsigned char>(c));

	for (const std::string& command : CLEAR_COMMANDS) {
		if (line_c.rfind(command, 0) == 0)
			return true;
	}

	return false;
}


// ==========
// = PUBLIC =
// ==========
bool	send_line(int fd, std::string line) {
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
bool	handle_line(int fd, const std::string& input, bool& quit, bool& clean_on_ok) {
	std::string line = translate(input);
	if (line == QUIT_CMD)
		quit = true;

	clean_on_ok = should_clear(line);
	return send_line(fd, line);
}

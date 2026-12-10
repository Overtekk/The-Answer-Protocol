/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   logger.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/08 15:44:33 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/10 10:41:07 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <string>

# include "server/Logger.hpp"
# include "server/TCPSession.hpp"
# include "utils/utils.h"


// Construct the source (IP - Username) or (IP) for the log
static std::string	make_source(TCPSession& session) {
	if (session.getUsername().empty())
		return session.getIP();
	return session.getIP() + " - " + session.getUsername();
}


// === PUBLIC LOGS FUNCTIONS ===
// Print a log message of level INFO
void	print_server_log_message(TCPSession &session, const std::string &msg) {
	print_log(make_source(session), msg);
}


// Print a log message of level WARNING
void	print_server_log_warning(TCPSession &session, const std::string &msg) {
	print_log_warn(make_source(session), msg);
}


// Print a log message of level ERROR
void	print_server_log_error(TCPSession &session, const std::string &msg) {
	print_log_error(make_source(session), msg);
}


// Log a response sent by the server to a client (the error codes are logged here too).
void	print_server_log_response(TCPSession &session, const std::string &response) {
	// Who receives the response: the username, or the IP if the client is not logged yet
	std::string	receiver = session.getUsername().empty() ? session.getIP() : session.getUsername();

	// One response = one log line: remove the last '\n' and replace the others (ex: room description)
	std::string	text = response;
	while (!text.empty() && (text.back() == '\n' || text.back() == '\r'))
		text.pop_back();
	for (char& c : text) {
		if (c == '\n')
			c = '|';
	}

	std::string	msg = "[Server > " + receiver + "] " + text;

	// "ERR 404 ROOM_NOT_FOUND : ..." is an error sent to the client
	if (text.rfind("ERR ", 0) == 0)
		print_log_warn(make_source(session), msg);
	else
		print_log(make_source(session), msg);
}

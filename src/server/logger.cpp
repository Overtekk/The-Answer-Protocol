/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   logger.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/08 15:44:33 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/01 15:59:24 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


# include "utils.h"

# include "server/logger.hpp"
# include "server/TCPSession.hpp"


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

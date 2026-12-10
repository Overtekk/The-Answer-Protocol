/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   commands_login.cpp                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 10:04:24 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/10 10:04:55 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <string>
# include <tuple>

# include "server/CommandHandler.hpp"
# include "server/TCPEnumsType.hpp"
# include "server/TCPSession.hpp"
# include "server/TCPEvent.hpp"
# include "server/Logger.hpp"
# include "server/manager/GasterManager.hpp"
# include "protocol/TCPError.hpp"
# include "config/config_messages.h"
# include "utils/utils.h"


void	CommandHandler::commandLoggingUsernameChange(TCPSession& session, std::string& argument) {
	commandConnect(session, argument);
	return;
}


void	CommandHandler::commandLoggingUsernameKeep(TCPSession& session, std::string& argument) {
	std::ignore = argument;
	std::string wanted_name = session.getTmpUsername();

	 if (!_manager.reconnectPlayer(wanted_name)) {
		print_server_log_error(session, logKeepFailed(wanted_name));
		session.setSessionState(SessionState::CONNECTED);
		session.add_msg_to_buffer(ERR_CONNECTION_FAILED);
		return;
	 }

	session.setUsername(wanted_name);
	session.setSessionState(SessionState::AUTHENTICATED);

	const std::string zone = _manager.getPlayerRoom(wanted_name);
	print_server_log_message(session, LOG_JOINED_GAME);
	_evt_handler.TCP_spawn_event(wanted_name, zone, true);
	session.add_msg_to_buffer(getTCP_OK_operation(SERVER_OK_CONNECTED));
	return;
}


void	CommandHandler::commandLoggingUsernameErase(TCPSession& session, std::string& argument) {
	std::ignore = argument;
	std::string wanted_name = session.getTmpUsername();

	if (!_manager.deletePlayer(wanted_name)) {
		print_server_log_error(session, logKeepFailed(wanted_name));
		session.setSessionState(SessionState::CONNECTED);
		session.add_msg_to_buffer(ERR_CONNECTION_FAILED);
		return;
	}

	commandConnect(session, wanted_name);
	return;
}


void	CommandHandler::commandHelpLogging(TCPSession &session, std::string &argument) {
	// No argument: show the general list
	if (argument.empty()) {
		session.add_msg_to_buffer(getTCP_OK_operation(okHelpLoggingCommand));
		return;
	}

	captalize_the_string(argument);

	// Unknown command: show the general list
	UsernameLoggingCommand	help_cmd;
	if (!parseUsernameLoggingCommand(argument, help_cmd)) {
		session.add_msg_to_buffer(getTCP_OK_operation(okHelpLoggingCommand));
		return;
	}

	switch (help_cmd) {
		case UsernameLoggingCommand::DELETE:	session.add_msg_to_buffer(getTCP_OK_operation(helpDeleteCommand));	break;
		case UsernameLoggingCommand::KEEP:		session.add_msg_to_buffer(getTCP_OK_operation(helpKeepCommand));	break;
		case UsernameLoggingCommand::CHANGE:	session.add_msg_to_buffer(getTCP_OK_operation(helpChangeCommand));	break;
		case UsernameLoggingCommand::QUIT:		session.add_msg_to_buffer(getTCP_OK_operation(helpQuitCommand));	break;
		case UsernameLoggingCommand::HELP:		session.add_msg_to_buffer(getTCP_OK_operation(helpHelpCommand));	break;
	}
	return;
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tcp_server.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/07 15:22:45 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/14 13:10:31 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <iostream>
# include <unistd.h>
# include <system_error>

# include "server/TCPServer.hpp"
# include "server/TCPEvent.hpp"
# include "server/CommandHandler.hpp"
# include "server/TCPEvent.hpp"
# include "server/Logger.hpp"
# include "protocol/TCPError.hpp"
# include "config/config_messages.h"
# include "utils/utils.h"


// ============================================================================
// =====================       CONSTRUCTOR      ===============================
// ============================================================================
TCPServer::TCPServer(std::uint16_t port, CommandHandler& cmd_handler, TCPEvent& evt_handler, bool save_log) :
	_listen_socket(-1),
	_cmd_handler(cmd_handler),
	_evt_handler(evt_handler),
	_is_running(false),
	_save_log_in_file(save_log)
{
	init(port);
	std::ignore=_save_log_in_file; //todo with the logger
}

// ============================================================================
// =========================       PUBLIC      ================================
// ============================================================================
// * Run the server. *
void	TCPServer::run() {
	_is_running = true;

	while (_is_running) {
		// make the enemies play (before buildPollFds, so new messages are sent right away)
		_cmd_handler.updateCombats(_sessions);
		_cmd_handler.sendMessages(_sessions);
		_evt_handler.updateEvents(_sessions);
		buildPollFds();

		int return_value = poll(_poll_fds.data(), _poll_fds.size(), 100);
		if (return_value == -1) {
			// ctrl + c
			if (errno == EINTR) {
				continue;
			}
			print_log_error("TCPServer", errPoll(std::strerror(errno)));
		}
		// timeout
		else if (return_value == 0) {
			continue;
		}

		for (auto& pfd : _poll_fds) {
			int fd = pfd.fd;
			short revents = pfd.revents;
			// nothing
			if (revents == 0) {
				continue;
			}
			// console input (stdin)
			else if (fd == STDIN_FILENO && (revents & POLLIN)) {
				handleStdinRead();
				_evt_handler.updateEvents(_sessions);
			}
			// new client
			else if (fd == _listen_socket.getFD() && revents & POLLIN) {
				handleNewConnection();
			}
			// client wants to disconnected
			else if (revents & (POLLERR | POLLHUP | POLLNVAL)) {
				auto it = _sessions.find(fd);
				if (it != _sessions.end()) {
					print_server_log_message(*(it->second), CONNEXION_DROPPED);
				}
				disconnectedClient(fd);
			}
			// read client message
			else if (revents & POLLIN) {
				handleClientRead(fd);
			}
			// send buffered client data
			else if (revents & POLLOUT) {
				handleClientWrite(fd);
			}
		}
	}
}

// * Stop the server. *
void	TCPServer::stop() { _is_running = false; }

// ============================================================================
// =========================      PRIVATE      ================================
// ============================================================================
// --- INIT SOCKET ---
// * Init the server with the port in argument. *
void	TCPServer::init(std::uint16_t port) {
	// AF_INET = Address Family: Internet (protocol IPv4).
	// SOCK_STREAM = TCP protocol (packages arrives in order, no duplicated, no loses).
	// 0 = let the system choose which protocol to use by default.
	int	fd = socket(AF_INET, SOCK_STREAM, 0);
	if (fd == -1) {
		print_log_error("TCPServer", errSocketCreate(std::strerror(errno)));
		throw std::system_error();
	}

	// SOL_SOCKET = set option at the socket API level.
	// SO_REUSEADDR = allows immediate reuse of local address/port.
	int opt = 1;
	setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

	struct sockaddr_in addr;
	std::memset(&addr, 0, sizeof(addr));

	addr.sin_family = AF_INET;
	// htons() = Host To Network Short (converts 16-bit integer from host byte order to network byte order)
	addr.sin_port = htons(port);
	// INADDR_ANY = accept all connexions (localhost + local ip)
	addr.sin_addr.s_addr = htonl(INADDR_ANY);

	// attach the socket to the machine IP and port (error if -1).
	if (bind(fd, reinterpret_cast<struct sockaddr*>(&addr), sizeof(addr)) == -1) {
		// log before close(): close() can change errno
		print_log_error("TCPServer", errSocketBind(std::strerror(errno)));
    	close(fd);
		throw std::system_error();
	}
	// put the socket in passive mode to accept incoming client connections.
	// SOMAXCONN = (Socket Maximum Connections) use max queue allowed by the OS.
	if (listen(fd, SOMAXCONN) == -1) {
		print_log_error("TCPServer", errSocketListen(std::strerror(errno)));
    	close(fd);
		throw std::system_error();
	}

	// Transfert fd to the class socket.
	_listen_socket = TCPSocket(fd);
}

// -- HANDLE NETWORK ---
// * Populate the pollfd vector with descriptors and monitored events. *
void	TCPServer::buildPollFds() {
	_poll_fds.clear();

	// Add stdin for debug console commands
	struct pollfd stdin_pfd;
	stdin_pfd.fd = STDIN_FILENO;
	stdin_pfd.events = POLLIN;
	stdin_pfd.revents = 0;
	_poll_fds.push_back(stdin_pfd);

	// Add listen socket
	struct pollfd listen_pdf;
	listen_pdf.events = POLLIN;	// tell when a new client wants to connect
	listen_pdf.revents = 0;
	listen_pdf.fd = _listen_socket.getFD();
	_poll_fds.push_back(listen_pdf);

	// Add each client session
	for (const auto& [fd, session] : _sessions) {
		struct pollfd client_pfd;
		client_pfd.fd = fd;
		client_pfd.events = POLLIN;
		if (session->hasDataToSend()) {
			client_pfd.events |= POLLOUT;
		}
		client_pfd.revents = 0;
		_poll_fds.push_back(client_pfd);
	}

}

// * Connect a client to the server. *
void	TCPServer::handleNewConnection() {
	struct sockaddr_in client_addr;
	socklen_t client_len = sizeof(client_addr);
	int client_fd = accept(
		_listen_socket.getFD(), reinterpret_cast<struct sockaddr*>(&client_addr), &client_len);

	if (client_fd == -1) {
		print_log_error("TCPServer", errSocketAccept(std::strerror(errno)));
		return;
	}

	// INET_ADDRSTRLEN = the maximum number of characters needed to hold an IPv4 address string in presentation format.
	// Get client IP and port
	char ip_str[INET_ADDRSTRLEN];
	inet_ntop(AF_INET, &client_addr.sin_addr, ip_str, sizeof(ip_str));
	uint16_t client_port = ntohs(client_addr.sin_port);

	TCPSocket client_socket(client_fd);
	_sessions[client_fd] = std::make_unique<TCPSession>(std::move(client_socket), ip_str, client_port);
	print_server_log_message(*_sessions[client_fd], logClientConnected(client_fd));
	_sessions[client_fd]->add_msg_to_buffer(getTCP_OK_operation(SERVER_HELLO));
	_sessions[client_fd]->add_msg_to_buffer(SERVER_ASK_USERNAME);
}

// * Handle standard input from console. *
void	TCPServer::handleStdinRead() {
	std::string command;
	if (!std::getline(std::cin, command)) {
		return;
	}

	if (command.empty()) {
		return;
	}

	// Log every command typed in the server console
	print_log("Console", logServerCommand(command));

	if (command == "stop" || command == "quit") {
		stop();
		return;
	}
	else if (command.rfind("kill", 0) == 0) {
		_cmd_handler.processAdminCommand(command, _sessions);

		// Get the killed player name (after "kill ")
		size_t	index_arg = command.find_first_of(' ');
		if (index_arg == std::string::npos) {
			return;
		}
		std::string	target = command.substr(index_arg + 1);

		// Free the client if he was in a battle
		for (auto& [fd, session] : _sessions) {
			if (session->getUsername() == target
				&& session->getSubSessionState() == SubSessionState::IN_COMBAT) {
				session->setSubSessionState(SubSessionState::MOVING);
				session->add_msg_to_buffer(getTCP_OK_operation(ADMIN_KILL_CMD));
			}
		}
		return;
	}

	else if (command.rfind("give", 0) == 0) {
		_cmd_handler.processAdminCommand(command, _sessions);
		return;
	}

	print_log_warn("Console", logUnknownConsoleCommand(command));
}

// * Read incoming data from a client. *
void	TCPServer::handleClientRead(int fd) {
	// Find the client
	auto it = _sessions.find(fd);
	if (it == _sessions.end()) {
		return;
	}

	// Read the message
	OperationState state = it->second->readData();
	if (state == OperationState::DECONNEXION || state == OperationState::NETWORK_ERROR) {
		print_server_log_message(*(it->second), CONNEXION_CLOSED_CLIENT);
		_cmd_handler.clearDisconnectedPlayer(*it->second);
		disconnectedClient(fd);
		return;
	}

	// Extract the lines
	auto lines = it->second->extractCompleteLines();

	// Send the line to the command handler
	for (const auto& line : lines) {
		_cmd_handler.processCommand(*(it->second), line);
		_evt_handler.updateEvents(_sessions);
	}
}

// * Empty the buffer of the client when socket is ready to be written (POLLOUT). *
void	TCPServer::handleClientWrite(int fd) {
	// Find the client
	auto it = _sessions.find(fd);
	if (it == _sessions.end()) {
		return;
	}

	//
	OperationState state = it->second->sendPendingData();
	if (state == OperationState::ERROR) {
		print_server_log_error(*(it->second), ERR_DISCONNECTED_MSG);
		disconnectedClient(fd);
		return;
	}

	// Handle question asking to disconnect
	if (!it->second->hasDataToSend() and it->second->getSessionState() == SessionState::CLOSING) {
		print_server_log_message(*(it->second), DISCONNEXION_MSG);
		disconnectedClient(fd);
		return;
	}
}

// * Disconnect a client. *
void	TCPServer::disconnectedClient(int fd) {
	_sessions.erase(fd);

	// Updates the sessions list
	_evt_handler.updateEvents(_sessions);
}

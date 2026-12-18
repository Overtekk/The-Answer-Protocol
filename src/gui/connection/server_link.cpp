/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server_link.cpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbuchy <nbuchy@student.42lehavre.fr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/20 13:48:05 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/18 14:07:19 by nbuchy           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <deque>
# include <iostream>
# include <poll.h>
# include <csignal>
# include <pstl/glue_algorithm_defs.h>
# include <string.h>
# include <queue>
# include <string>
# include <utility>
# include <vector>

#include "gui/connection/event_struct.h"
# include "server/TCPSocket.hpp"
# include "protocol/TCPError.hpp"
# include "gui/connection/ServerLink.hpp"
# include "utils/common.h"
// # include "gui/connection/event_struct.h"


ServerLink::ServerLink(
	int argc,
	char** argv,
	bool debug
):
	_fd(connect_client_to_tcp(argc, argv)),
	_sock(TCPSocket(this->_fd)),
	_connected(this->_fd != -1),
	debug(debug)
{}

ServerLink::~ServerLink() {
	this->send_commande("QUIT", Commande::QUIT);
	close(this->_fd);
}

void	ServerLink::recive() {
	pollfd 						fdp = pollfd {this->_fd, POLLIN, 0};
	size_t						pos;

	while (this->_connected and poll(&fdp, 1, 0) > 0)
	{
		if (fdp.revents & (POLLIN | POLLHUP)) {
			char	tmp[RECIVE_SIZE];
			ssize_t	bytes_readed;
			bytes_readed = this->_sock.receiveData(tmp, sizeof(tmp));

			if (bytes_readed > 0) {
				this->_buffer.append(tmp, bytes_readed);
			}
			// If the server send a shutdown signal, bytes_readed is equal to 0
			else if (bytes_readed == 0)
			{
				this->_connected = false;
			}
		}
	}

	pos = this->_buffer.find('\n');
	while (pos != std::string::npos)
	{
		const std::string &sub_str = _buffer.substr(0, pos);

		if (sub_str.length() > 0) {
			// skip the greeting lines send automaticaly by the server and EVT
			if (sub_str != "OK hello proto=1" and sub_str != "Use \"connect [USERNAME]\" to launch the game") {
				if (sub_str.find("EVT") == 0) {
					addEvent(sub_str);
				}
				else {
					this->lines.push(sub_str);
				}
			}
		}
			this->_buffer.erase(0, pos + 1);
			pos = this->_buffer.find('\n');
	}
}

const std::string	ServerLink::_extractLine() {
	// get the commande result and pop it
	std::string line = std::move(this->lines.front());
	this->lines.pop();

	// remove the commande from the commande_log to recall it later if needed
	commande_log.pop_front();

	return (line);
}

//=============================================================================
//==============================  EVENT  ======================================
//=============================================================================

bool					ServerLink::hasEvent(EventType type) {
	if (events.find(type) == events.end()) {
		return (false);
	}
	return (not events.at(type).empty());
}

void					ServerLink::addEvent(std::string line) {
	EventData	evt_data = parse_event(line);

	if (hasEvent(evt_data.type) == false) {
		events.emplace(evt_data.type, std::deque<EventData>());
	}
	events.at(evt_data.type).push_back(evt_data);
}

std::vector<EventData*>	ServerLink::getEvent(EventType type) {
	std::vector<EventData*> result;

	for (auto &evt_data: events.at(type)) {
		result.push_back(&evt_data);
	}
	return (result);
}

void					ServerLink::clearEvents() {
	for (auto &event_queue: events) {
		event_queue.second.clear();
	}
}

//=============================================================================
//============================= CONNECT =======================================
//=============================================================================

bool					ServerLink::connect(const std::string &user_name, bool keep) {
	std::string line;

	line = getSend(Commande::CONNECT, user_name);

	// handle the case where the name was arlready used
	if (line.find("\"" + user_name + "\" already exist.") == 0) {
		std::cout << "== PLAYER ALREADY USED ==\n";
		if (keep == true) {this->send_commande("keep " + user_name, Commande::CONNECT); }
		else {this->send_commande("delete " + user_name, Commande::CONNECT); }
		return false;
	}

	// return true when connected
	if (line.find("OK connected") == 0) {std::cout << "CONNECTED !\n"; return (true); }

	// return false otherwise
	return false;
}

//=============================================================================
//=============================   SEND   ======================================
//=============================================================================

void					ServerLink::send_commande(const std::string &commande, Commande type)
{
	this->_sock.sendData(commande + "\n");
	this->commande_log.push_back(type);
}

//=============================================================================
//=============================   GET   =======================================
//=============================================================================

const std::string		ServerLink::getReply(const Commande &command){
	if (this->lines.empty() == true or this->commande_log.front() != command) { return (""); }

	if (this->debug == true) {std::cout << "[DEBUG] " << commandToString(command) << " responce = [" << this->lines.front() << "]\n"; }
	return (_extractLine());
}

const std::string		ServerLink::look() {
	return (getSend(Commande::LOOK, "--details"));
}

const std::string		ServerLink::move(const std::string &direction) {
	return (getSend(Commande::MOVE, direction));
}

const std::string		ServerLink::take(const std::string &item_id) {
	return (getSend(Commande::TAKE, item_id));
}

const std::string		ServerLink::inventory() {
	return (getSend(Commande::INVENTORY, "--details"));
}

const std::string		ServerLink::drop(const std::string &item_id) {
	return (getSend(Commande::DROP, item_id));
}

const std::string		ServerLink::useItem(const std::string &item_id) {
	return (getSend(Commande::USE_ITEM, item_id));
}

//=============================================================================
//============================   UTILS   ======================================
//=============================================================================

bool					ServerLink::isConnected() const
{
	return (this->_connected);
}

const std::string	ServerLink::commandToString(const Commande &command) {
	switch (command) {
		case Commande::CONNECT: return ("CONNECT");
		case Commande::LOOK: return ("LOOK");
		case Commande::MOVE: return ("MOVE");
		case Commande::TAKE: return ("TAKE");
		case Commande::INVENTORY: return ("INVENTORY");
		case Commande::DROP: return ("DROP");
		case Commande::USE_ITEM: return ("USE ITEM");
		case Commande::QUIT: return ("QUIT");
	}
	return ("");
}

const std::vector<TCPErrorCode>	ServerLink::_getCommandErrors(const Commande &command) {
	std::vector<TCPErrorCode>	result = {};
	switch (command) {
		case Commande::CONNECT: result = {TCPErrorCode::NAME_IN_USE, TCPErrorCode::INVALID_USERNAME, TCPErrorCode::MISSING_USERNAME}; break;
		case Commande::LOOK: result = {}; break;
		case Commande::MOVE: result = {TCPErrorCode::ROOM_NOT_FOUND}; break;
		case Commande::TAKE: result = {TCPErrorCode::ITEM_NOT_FOUND}; break;
		case Commande::INVENTORY: result = {}; break;
		case Commande::DROP: result = {TCPErrorCode::ITEM_NOT_IN_INVENTORY}; break;
		case Commande::USE_ITEM: result = {TCPErrorCode::ITEM_NOT_IN_INVENTORY, TCPErrorCode::INVALID_ITEM}; break;
		case Commande::QUIT: result = {}; break;
	}
	return result;
}

bool							ServerLink::isError(const std::string reply, const Commande &command) {
	std::vector<TCPErrorCode>	errors = _getCommandErrors(command);
	std::string					str;

	for (auto &error : errors) {
		str = getTCP_error(error);
		if (str.substr(0, str.size() - 2) == reply) { return (true); }
	}
	return (false);
}

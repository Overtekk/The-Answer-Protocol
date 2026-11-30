/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   TCP_event.cpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: npillet <npillet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 09:26:13 by npillet           #+#    #+#             */
/*   Updated: 2026/11/26 14:49:43 by npillet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <string>
# include <vector>
# include <cstddef>

# include "server/TCP_event.hpp"
# include "server/TCPSession.hpp"
# include "server/manager/GasterManager.hpp"
# include "config/config_messages.h"


// ============================================================================
// =====================       CONSTRUCTOR      ===============================
// ============================================================================
TCPEvent::TCPEvent(GasterManager& manager): _manager(manager) {}


// ============================================================================
// =========================       PUBLIC      ================================
// ============================================================================
// * Updates the events *
void TCPEvent::updateEvents(std::unordered_map<int, std::unique_ptr<TCPSession>>& sessions) {
	_sessions_list.clear();

	for (auto& it : sessions) {
		TCPSession& other = *it.second;
		if (other.getSessionState() != SessionState::AUTHENTICATED)
			continue;
		
		SessionDetails session;
		session.player_session = &other;
		session.player_name = other.getUsername();
		_sessions_list.push_back(session);
	}
}


// * Handles Room Events. *
void TCPEvent::TCP_room_event(TCPSession& session, const std::string& zone_name, bool leave) {
	std::string	event;

	// Retrieve the event
	if (leave == true)
		event = LeaveRoomEvent(session.getUsername(), zone_name);
	else
		event = EnterRoomEvent(session.getUsername(), zone_name);

	std::string stats = TCP_stats_event(zone_name);

	// Sends event to every players in the room
	for (const SessionDetails& other : _sessions_list) {
		// Players are not in the same room 
		if (_manager.getPlayerRoom(other.player_name) != zone_name)
			continue;

		// To avoid notifying session moving
		if (other.player_session != &session)
			other.player_session->add_msg_to_buffer(event);
		
		other.player_session->add_msg_to_buffer(stats);
	}
}


// * Handles Global Event. *
// void TCPEvent::TCP_global_event(TCPSession& session) { // todo
// 	;
// }


// * Handle Group Events. *
// void TCPEvent::TCP_group_event(TCPSession& session, std::string& group_name) { // todo
// 	// Player receives an invite
// 	session.add_msg_to_buffer(GroupInviteEvent(session.getUsername(), group_name));

// 	// Player joins a group
// 	session.add_msg_to_buffer(GroupJoinEvent(session.getUsername(), group_name));

// 	// Player leaves a group
// 	session.add_msg_to_buffer(GroupLeaveEvent(session.getUsername(), group_name));
// }


// * Handles Stats Event. *
std::string TCPEvent::TCP_stats_event(const std::string& zone_name) {
	int	count = 0;

	// Counts the players in the same room
	for (const SessionDetails& other : _sessions_list) {
		if (_manager.getPlayerRoom(other.player_name) == zone_name)
			count += 1;
	}

	return StatsPlayersEvent(std::to_string(count));
}


// ============================================================================
// =========================       PRIVATE      ===============================
// ============================================================================
// * Makes a list of players included for the event message. *
std::vector<std::string> TCPEvent::getServerPlayers() {
	std::string					raw_list = _manager.getListOfPlayers();
	std::vector<std::string>	player_list;
	std::string					delim = ", ";
	size_t						start = 0;
	size_t						pos;

	std::string	token = raw_list.substr(raw_list.find("[") + 1, raw_list.find("]") - raw_list.find("[") - 1);

	while ((pos = token.find(delim, start)) != std::string::npos) {
		player_list.push_back(token.substr(start, pos - start));
		start = pos + delim.length();
	}
	player_list.push_back(token.substr(start));

	return player_list;
}

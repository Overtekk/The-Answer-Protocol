/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   TCP_event.cpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: npillet <npillet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 09:26:13 by npillet           #+#    #+#             */
/*   Updated: 2026/12/02 09:55:13 by npillet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <string>
# include <vector>
# include <cstddef>

# include "server/TCP_event.hpp"
# include "server/TCPSession.hpp"
# include "server/manager/GasterManager.hpp"
# include "server/CommandHandler.hpp"
# include "config/config_messages.h"


// ============================================================================
// =====================       CONSTRUCTOR      ===============================
// ============================================================================
TCPEvent::TCPEvent(GasterManager& manager): _manager(manager) {}


// ============================================================================
// =========================       PUBLIC      ================================
// ============================================================================
// * Updates the list of players *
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

	std::string	stats = TCP_stats_event(session.getUsername(), zone_name, false);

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
std::string TCPEvent::TCP_stats_event(const std::string& player_name, const std::string& zone_name, bool spawn) {
	int	count = 0;

	// Counts the players in the same room
	for (const SessionDetails& other : _sessions_list) {
		if (other.player_name == player_name)
			continue;

		if (_manager.getPlayerRoom(other.player_name) == zone_name)
			count += 1;
	}

	if (spawn == true)
		count += 1;

	return StatsPlayersEvent(std::to_string(count));
}

// * Handles Item Events *
void TCPEvent::TCP_item_event(TCPSession& session, const std::string& item_name, std::string item_type, bool take) {
	std::string	zone_name = _manager.getPlayerRoom(session.getUsername());

	std::string	event;
	// Retrieve the event
	if (take == true)
		event = TakeItemEvent(session.getUsername(), item_name);
	else
		event = DropItemEvent(session.getUsername(), item_name, item_type);

	// Sends event to every players in the room
	for (const SessionDetails& other : _sessions_list) {
		// Players are not in the same room
		if (_manager.getPlayerRoom(other.player_name) != zone_name)
			continue;

		// To avoid session self-notifying
		if (other.player_session != &session)
			other.player_session->add_msg_to_buffer(event);
	}
}

// * Handles Spawn Event. *
void TCPEvent::TCP_spawn_event(const std::string& player_name, const std::string& player_zone, bool spawn) {
	std::string	stats = TCP_stats_event(player_name, player_zone, spawn);
	std::string	event;

	if (spawn == true)
		event = SpawnEvent(player_name);
	else
		event = DespawnEvent(player_name);

	// Sends event to every players in the room
	for (const SessionDetails& other : _sessions_list) {
		if (other.player_name == player_name)
			continue;

		// Players are not in the same room
		if (_manager.getPlayerRoom(other.player_name) != player_zone)
			continue;

		// To avoid notifying session spawning
		if (other.player_name != player_name)
			other.player_session->add_msg_to_buffer(event);

		other.player_session->add_msg_to_buffer(stats);
	}
}

// * Handles Combat Events. *
void TCPEvent::TCP_combat_event(TCPSession& session, bool start) {
	std::string	zone_name = _manager.getPlayerRoom(session.getUsername());
	std::string	event;

	// Retrieve the event
	if (start == true)
		event = StartFightEvent(session.getUsername());
	else
		event = EndFightEvent(session.getUsername());

	// Sends event to every players in the room
	for (const SessionDetails& other : _sessions_list) {
		// Players are not in the same room
		if (_manager.getPlayerRoom(other.player_name) != zone_name)
			continue;

		// To avoid notifying session moving
		if (other.player_session != &session)
			other.player_session->add_msg_to_buffer(event);
	}
}

// * Handles Death Event. *
void TCPEvent::TCP_death_event(TCPSession& session) {
	std::string	zone_name = _manager.getPlayerRoom(session.getUsername());
	std::string	event = DeathEvent(session.getUsername());

	// Sends event to every players in the room
	for (const SessionDetails& other : _sessions_list) {
		// Players are not in the same room
		if (_manager.getPlayerRoom(other.player_name) != zone_name)
			continue;

		// To avoid notifying session moving
		if (other.player_session != &session)
			other.player_session->add_msg_to_buffer(event);
	}
}

// === UTILS ===
// * Retrieves the item type *
std::string TCPEvent::getItemType(TCPSession& session, const std::string& item_name) {
	std::string	start_delim = "type: ";
	std::string	end_delim = " | ";
	size_t		start = 0;
	size_t		pos;
	std::string	item_type = "";

	// Get the item requested
	std::string result = _manager.getItemStat(session.getUsername(), item_name, false);
	if (result.empty())
		return "";

	size_t		pos_start_delim = result.find(start_delim);
	if (pos_start_delim == std::string::npos)
		return "";

	std::string	token = result.substr(pos_start_delim + 6, pos_start_delim);
	if ((pos = token.find(end_delim, start)) != std::string::npos)
		item_type = token.substr(start, pos - start);

	return item_type;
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

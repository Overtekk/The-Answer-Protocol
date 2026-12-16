/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tcp_event.cpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 09:26:13 by npillet           #+#    #+#             */
/*   Updated: 2026/12/16 10:52:50 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <string>
# include <vector>
# include <cstddef>
# include <memory>
# include <unordered_map>
# include <nlohmann/json.hpp>

# include "server/TCPEnumsType.hpp"
# include "server/TCPEvent.hpp"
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
void		TCPEvent::updateEvents(std::unordered_map<int, std::unique_ptr<TCPSession>>& sessions) {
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
void		TCPEvent::tcpRoomEvent(TCPSession& session, const std::string& zone_name, bool leave) {
	std::string	event;

	// Retrieve the event
	if (leave == true)
		event = LeaveRoomEvent(session.getUsername(), zone_name);
	else
		event = EnterRoomEvent(session.getUsername(), zone_name);

	std::string	stats = tcpStatsEvent(session.getUsername(), zone_name, false);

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


// * Handle Group Events. *
void		TCPEvent::tcpGroupEvent(TCPSession& client, GroupEventType type, const std::vector<std::string>& members_list, const std::string& invited_player) {
	for (const SessionDetails& session : _sessions_list) {

		switch (type) {
			case (GroupEventType::INVITE):

				if (invited_player != session.player_name)
					continue;

				else
					session.player_session->add_msg_to_buffer(GroupInviteEvent(session.player_name, client.getUsername()));

				break;

			case (GroupEventType::JOIN):

				for (const auto& member_name : members_list) {
					if (member_name == session.player_name)
						session.player_session->add_msg_to_buffer(GroupJoinEvent(client.getUsername()));
				}

				break;

			case (GroupEventType::LEAVE):

				for (const auto& member_name : members_list) {
					if (member_name == session.player_name)
						session.player_session->add_msg_to_buffer(GroupLeaveEvent(client.getUsername()));
				}

				break;
		}
	}
}


std::string	TCPEvent::tcpStatsEvent(const std::string& player_name, const std::string& zone_name, bool spawn) {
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


void		TCPEvent::tcpItemEvent(TCPSession& session, const std::string& item_name, std::string item_type, bool take) {
	std::string	zone_name = _manager.getPlayerRoom(session.getUsername());

	std::string	event;
	// Retrieve the event
	if (take == true)
		event = TakeItemEvent(session.getUsername(), item_name, item_type);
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


void		TCPEvent::tcpSpawnEvent(const std::string& player_name, const std::string& player_zone, bool spawn) {
	std::string	stats = tcpStatsEvent(player_name, player_zone, spawn);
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


void		TCPEvent::tcpCombatEvent(TCPSession& session, bool start) {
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


void		TCPEvent::tcpDeathEvent(TCPSession& session) {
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
std::string	TCPEvent::getItemType(TCPSession& session, const std::string& item_name) {
	std::string result = _manager.getItemStat(session.getUsername(), item_name, false);
	if (result.empty())
		return "";

	return nlohmann::json::parse(result).value("type", "");
}


// ============================================================================
// =========================       PRIVATE      ===============================
// ============================================================================
// * Makes a list of players included for the event message. *
std::vector<std::string>	TCPEvent::getServerPlayers() {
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

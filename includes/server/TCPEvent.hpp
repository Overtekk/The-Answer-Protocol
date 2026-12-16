/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   TCPEvent.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 10:22:19 by npillet           #+#    #+#             */
/*   Updated: 2026/12/16 10:34:04 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

# include <string>
# include <vector>
# include <unordered_map>
# include <memory>

# include "server/TCPEnumsType.hpp"
# include "server/manager/GasterManager.hpp"
# include "server/TCPSession.hpp"


struct SessionDetails {
	TCPSession* player_session;
	std::string	player_name;
};


class TCPEvent {
	private:
		GasterManager&				_manager;
		std::vector<SessionDetails>	_sessions_list;

		// Utils
		std::vector<std::string>		getServerPlayers();

	public:
		// --- CONSTRUCTOR ---
		explicit TCPEvent(GasterManager& manager);
		// --- DESTRUCTOR ---
		~TCPEvent() = default;

		void		updateEvents(std::unordered_map<int, std::unique_ptr<TCPSession>>& sessions);

		void		tcpRoomEvent(TCPSession& session, const std::string& zone_name, bool leave);
		void		tcpGlobalEvent(TCPSession& session);
		void		tcpGroupEvent(TCPSession& client, GroupEventType type, const std::vector<std::string>& members_list, const std::string& invited_player = "");

		std::string	tcpStatsEvent(const std::string& player_name, const std::string& zone_name, bool spawn);

		void		tcpSpawnEvent(const std::string& player_name, const std::string& player_zone, bool spawn);
		void		tcpCombatEvent(TCPSession& session, bool start);
		void		tcpDeathEvent(TCPSession& session);

		void		tcpItemEvent(TCPSession& session, const std::string& item_name, std::string item_type, bool take);
		std::string	getItemType(TCPSession& session, const std::string& item_name);
};

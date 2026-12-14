/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   TCP_event.hpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: npillet <npillet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 10:22:19 by npillet           #+#    #+#             */
/*   Updated: 2026/12/01 14:17:00 by npillet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

# include <string>
# include <vector>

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

		void		TCP_room_event(TCPSession& session, const std::string& zone_name, bool leave);
		void		TCP_global_event(TCPSession& session);
		void		TCP_group_event(TCPSession& session, std::string& group_name);

		std::string	TCP_stats_event(const std::string& player_name, const std::string& zone_name, bool spawn);

		void		TCP_spawn_event(const std::string& player_name, const std::string& player_zone, bool spawn);
		void		TCP_combat_event(TCPSession& session, bool start);
		void		TCP_death_event(TCPSession& session);
		
		void		TCP_item_event(TCPSession& session, const std::string& item_name, std::string item_type, bool take);
		std::string	getItemType(TCPSession& session, const std::string& item_name);
};

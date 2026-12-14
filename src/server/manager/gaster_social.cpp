/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gaster_social.cpp                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 10:01:56 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/14 15:39:03 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <string>
# include <tuple>
# include <vector>

# include "base_class/entities/Player.hpp"
# include "config/WorldState.hpp"
# include "server/TCPEnumsType.hpp"
# include "server/manager/GasterManager.hpp"


// ==========
// = HELPER =
// ==========
static std::vector<std::string>	_get_scope_players(CHAT_SCOPE scope, const Player* ref_player, WorldState& state) {
	std::vector<std::string> player_list;

	// get the player room
	const std::string& player_room = ref_player->getZone();

	for (const auto& player : state.players) {
		// ONLY PLAYERS IN SAME ROOM
		if (scope == CHAT_SCOPE::LOCAL) {
			if (player.second->getZone() == player_room)
				player_list.push_back(player.second->getName());
		}

		// ONLY PLAYER IN SAME GROUP
		else if (scope == CHAT_SCOPE::GROUP) {

			if (!ref_player->isInGroup()) {
				player_list.push_back(ref_player->getName());
				break;
			}

			else if (player.second->isInGroup()) {
				if (ref_player->getGroup().name == player.second->getGroup().name)
					player_list.push_back(player.second->getName());
			}
		}

		// EVEYERONE
		else
			player_list.push_back(player.second->getName());
	}

	return player_list;
}


// ==========
// = PUBLIC =
// ==========
std::tuple<std::string, std::vector<std::string>>	GasterManager::sendChatMessage(const std::string &player_name, const std::string &message, CHAT_SCOPE scope) {
	std::vector<std::string> player_list = {};

	const Player* player = getPlayer(player_name);
	if (!player)
		return std::make_tuple("", player_list);

	std::string format_msg = "<" + player_name + "> " + message;

	player_list = _get_scope_players(scope, player, _world_state);

	return std::make_tuple(format_msg, player_list);
}

// -- Group --
const std::string	GasterManager::createGroup(const std::string &player_name, const std::string &group_name) {
	Player* player = getPlayer(player_name);
	if (!player)
		return "";

	Groups new_group;

	if (group_name.empty())
		new_group.name = player_name + "'s group";
	else
		new_group.name = group_name;

	new_group.leader = player;
	new_group.members.push_back(player);

	return "Group " + new_group.name + " successfully created!";
}

const std::string	GasterManager::joinGroup(const std::string &player_name) {
	Player* player = getPlayer(player_name);
	if (!player)
		return "";

	if (!player->getGroup().name.empty())
		return "ALREADY IN GROUP";

	return
}

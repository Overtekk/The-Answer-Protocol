/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gaster_social.cpp                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 10:01:56 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/16 11:02:17 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <string>
# include <tuple>
# include <vector>

# include "base_class/entities/Player.hpp"
# include "config/Groups.hpp"
# include "config/WorldState.hpp"
# include "server/TCPEnumsType.hpp"
# include "server/manager/GasterManager.hpp"
# include "config/config_messages.h"


// ==========
// = HELPER =
// ==========
static std::vector<std::string>	_get_scope_players(ChatScope scope, const Player* ref_player, WorldState& state) {
	std::vector<std::string> player_list;

	// get the player room
	const std::string& player_room = ref_player->getZone();

	for (const auto& player : state.players) {
		// ONLY PLAYERS IN SAME ROOM
		if (scope == ChatScope::LOCAL) {
			if (player.second->getZone() == player_room)
				player_list.push_back(player.second->getName());
		}

		// ONLY PLAYER IN SAME GROUP
		else if (scope == ChatScope::GROUP) {

			if (!ref_player->isInGroup()) {
				player_list.push_back(ref_player->getName());
				break;
			}

			else if (player.second->isInGroup()) {
				if (ref_player->getGroup()->leader == player.second->getGroup()->leader)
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
std::tuple<std::string, std::vector<std::string>>	GasterManager::sendChatMessage(const std::string &player_name, const std::string &message, ChatScope scope) {
	std::vector<std::string> player_list = {};

	const Player* player = getPlayer(player_name);
	if (!player)
		return std::make_tuple("", player_list);

	std::string scope_name = "GLOBAL";
	if (scope == ChatScope::LOCAL)
		scope_name = "ROOM";
	else if (scope == ChatScope::GROUP)
		scope_name = "GROUP";

	std::string format_msg = ChatEvent(scope_name, player_name, message);

	player_list = _get_scope_players(scope, player, _world_state);

	return std::make_tuple(format_msg, player_list);
}

// -- Group --
GroupResultReturn	GasterManager::createGroup(const std::string &player_name, const std::string &group_name) {
	GroupResultReturn result;

	Player* player = getPlayer(player_name);
	if (!player) {
		result.result = GroupReturn::PLAYER_NO_EXIST;
		return result;
	}

	// player in a group. Can't create a new one
	if (player->isInGroup()) {
		result.result = GroupReturn::IN_GROUP;
		return result;
	}

	// group name is player name + "'s group" if not provided
	std::string final_name = group_name.empty() ? player_name + "'s group" : group_name;

	// a group with this name already exists: the new one would overwrite it
	if (_world_state._groups.find(final_name) != _world_state._groups.end()) {
		result.result = GroupReturn::GROUP_NAME_TAKEN;
		return result;
	}

	// Create the group
	auto group = std::make_unique<Groups>();
	Groups* group_ptr = group.get();

	group_ptr->name = final_name;
	group_ptr->leader = player;

	_world_state._groups[group_ptr->name] = std::move(group);
	player->addToGroup(group_ptr);

	result.result = GroupReturn::SUCCESS;
	result.success_msg = successGroupCreated(group_ptr->name);

	return result;
}


GroupResultReturn	GasterManager::inviteToGroup(const std::string &player_name, const std::string &player_invited) {
	GroupResultReturn result;

	Player* player = getPlayer(player_name);
	if (!player) {
		result.result = GroupReturn::PLAYER_NO_EXIST;
		return result;
	}

	if (player->getGroup()->leader->getName() != player_name) {
		result.result = GroupReturn::NOT_LEADER;
		return result;
	}

	// player not in a group. Can't invite someone in
	if (!player->isInGroup()) {
		result.result = GroupReturn::NOT_IN_GROUP;
		return result;
	}

	// player invited do not exist
	Player* player_invited_ptr = getPlayer(player_invited);
	if (!player_invited_ptr) {
		result.result = GroupReturn::PLAYER_NO_EXIST;
		return result;
	}

	// player invited already in a group
	if (player_invited_ptr->isInGroup()) {
		result.result = GroupReturn::PLAYER_INVITED_IN_A_GROUP;
		return result;
	}

	if (player_invited_ptr->hasGroupInvitation()) {
		result.result = GroupReturn::ALREADY_INVITED;
		return result;
	}

	player_invited_ptr->clearGroupInvitation();

	player_invited_ptr->inviteToGroup(player->getGroup());

	result.result = GroupReturn::SUCCESS;
	result.success_msg = successGroupInvited(player_invited);
	result.group_name = player->getGroup()->name;

	return result;
}


GroupResultReturn	GasterManager::joinGroup(const std::string &player_name) {
	GroupResultReturn result;

	Player* player = getPlayer(player_name);
	if (!player) {
		result.result = GroupReturn::PLAYER_NO_EXIST;
		return result;
	}

	// player in a group. Can´t join another
	if (player->isInGroup()) {
		result.result = GroupReturn::IN_GROUP;
		return result;
	}

	if (!player->hasGroupInvitation()) {
		result.result = GroupReturn::NO_INVITATION;
		return result;
	}

	Groups* invited_group = player->getInvitedGroup();

	player->addToGroup(invited_group);

	result.result = GroupReturn::SUCCESS;
	result.success_msg = successGroupJoined(invited_group->name);
	result.group_name = player->getGroup()->name;

	for (const Player* member : player->getGroup()->members) {
		if (member->getName() == player->getName())
			continue;

		result.members_list.push_back(member->getName());
	}

	player->clearGroupInvitation();

	return result;
}


GroupResultReturn	GasterManager::leaveGroup(const std::string &player_name) {
	GroupResultReturn result;

	Player* player = getPlayer(player_name);
	if (!player) {
		result.result = GroupReturn::PLAYER_NO_EXIST;
		return result;
	}

	// player not in a group. Can't leave
	if (!player->isInGroup()) {
		result.result = GroupReturn::NOT_IN_GROUP;
		return result;
	}

	Groups* player_group = player->getGroup();

	result.group_name = player_group->name;
	for (const Player* member : player_group->members) {
		if (member == player)
			continue;

		result.members_list.push_back(member->getName());
	}

	removePlayerFromGroup(player);

	result.result = GroupReturn::SUCCESS;
	result.success_msg = SUCCESS_LEAVE_GROUP;

	return result;
}


GroupResultReturn	GasterManager::infoGroup(const std::string &player_name) {
	GroupResultReturn result;

	Player* player = getPlayer(player_name);
	if (!player) {
		result.result = GroupReturn::PLAYER_NO_EXIST;
		return result;
	}

	// player not in a group
	if (!player->isInGroup()) {
		result.result = GroupReturn::NOT_IN_GROUP;
		return result;
	}

	Groups* player_group = player->getGroup();

	std::string message = "\"Group Name\": \"" + player_group->name + "\", ";
	message += "\"Group Leader\": \"" + player_group->leader->getName() + "\", ";

	message += "\"Group Members\" [";
	for (const Player* member : player_group->members) {
		message += "\"" + member->getName() + "\", ";
	}

	message.pop_back();
	message.pop_back();
	message += "]";

	result.result = GroupReturn::SUCCESS;
	result.success_msg = message;

	return result;
}


// * Names of the OTHER members of the player's group (empty if no group). *
std::vector<std::string>	GasterManager::getGroupMates(const std::string& player_name) {
	std::vector<std::string> mates;

	Player* player = getPlayer(player_name);
	if (!player || !player->isInGroup())
		return mates;

	for (const Player* member : player->getGroup()->members) {
		if (member != player)
			mates.push_back(member->getName());
	}

	return mates;
}


// ===========
// = PRIVATE =
// ===========
void	GasterManager::removePlayerFromGroup(Player* player) {
	Groups* group = player->getGroup();
	if (!group)
		return;

	std::string group_name = group->name;
	player->removeFromGroup(group);

	// last member left: delete the group
	if (group->members.empty()) {

		std::vector<Player*> invited = group->invitation;
		for (Player* invited_player : invited)
			invited_player->clearGroupInvitation();

		_world_state._groups.erase(group_name);
	}
}

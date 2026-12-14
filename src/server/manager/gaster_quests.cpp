/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gaster_quests.cpp                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 11:13:11 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/10 11:13:39 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <string>
# include <unordered_map>

# include "base_class/entities/Player.hpp"
# include "core/QuestManager.hpp"
# include "server/manager/GasterManager.hpp"
# include "config/Enums.hpp"
# include "utils/utils.h"


const std::string	GasterManager::getPlayerQuests(const std::string& player_name) const {
	const Player* player = getPlayer(player_name);
	if (!player)
		return "";

	std::string str_list_quests = "[";

	for (const std::string& act_quests :   player->getCurrentQuests()) {
		str_list_quests += "{\"quest_id\": \"" + act_quests + "\", \"status\": \"";
		str_list_quests += quest_state_to_string(player->getQuestStatut(act_quests)) + "\"}, ";
	}

	for (const std::string& cmplt_quests :  player->getCompletedQuests()) {
		str_list_quests += "{\"quest_id\": \"" + cmplt_quests + "\", \"status\": \"";
		str_list_quests += quest_state_to_string(player->getQuestStatut(cmplt_quests)) + "\"}, ";
	}

	if (str_list_quests.size() > 1)
		str_list_quests.erase(str_list_quests.size() - 2);
	str_list_quests += "]";

	return str_list_quests;

}


const std::string	GasterManager::getQuestDescription(const std::string& player_name, const std::string& quest_id) const {
	const Player* player = getPlayer(player_name);
	if (!player)
		return "";

	if (player->getQuestStatut(quest_id) == QuestState::NOT_FOUND)
		return "Quest not found.";

	std::unordered_map<std::string, std::string> quest_info = _quest_manager.getQuestInformation(quest_id);
	if (quest_info.empty())
		return "Quest not found.";

	return "quest name: \"" + quest_info["name"] + "\", quest description: \"" + quest_info["description"] + "\"";
}

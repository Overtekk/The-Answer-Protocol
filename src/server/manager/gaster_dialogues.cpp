/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gaster_dialogues.cpp                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 11:13:56 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/29 14:01:59 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <string>

# include "base_class/rooms/Room.hpp"
# include "base_class/entities/Player.hpp"
# include "base_class/entities/Entity.hpp"
# include "base_class/entities/Enemy.hpp"
# include "core/QuestManager.hpp"
# include "server/manager/GasterManager.hpp"
# include "config/WorldConfig.hpp"
# include "config/Enums.hpp"
# include "config/config_messages.h"
# include "utils/utils.h"


// ==========
// = PUBLIC =
// ==========
TalkResult			GasterManager::getDialogue(const std::string& player_name, const std::string& entity_id) {
	TalkResult	result;

	Player* player = getPlayer(player_name);
	if (!player)
		return result;

	const Entity* entity = getEntity(entity_id);
	if (!entity)
		return result;

	// Get the room of the player
	Room* player_room = getRoom(player->getZone());
	if (!player_room) {
		print_log_error("GasterManager", errCantGetPlayerRoom(player->getName()));
		return result;
	}
	// Check if entity is in player room
	Entity* entity_in_room = player_room->getEntity(entity->getName());
	if (!entity_in_room) {
		print_log_warn("GasterManager", errEntityNotInRoom(player_name, entity->getName()));
		return result;
	}

	result.entity_name = entity->getName();
	result.entity_id = entity->getID();
	const auto& stages = _dialogue_manager.getStages(entity_id);
	if (stages.empty()) {

		// if shop
		if (entity->getType() == EnemyType::SHOP)
			result.status = TalkStatus::OPEN_SHOP;

		else
			result.status = TalkStatus::NO_DIALOGUE;

		return result;
	}

	// a spared enemy can have its own line
	if (Enemy* enemy = dynamic_cast<Enemy*>(entity_in_room); enemy && enemy->hasBeenSpared()) {
		std::optional<std::string> spared_line = _combat_manager.getSparedTalk(enemy);
		if (spared_line) {
			result.status = TalkStatus::OK;
			result.text = *spared_line;
			return result;
		}
	}

	// Get the next line of dialogue
	int limit = getTalkLimit(*player, stages);
	int index = player->getDialogueIndex(entity_id);
	int line_number = limit;
	bool advance = false;
	// Check if the dialogue is moving
	if (index < limit) {
		line_number = index + 1;
		advance = true;
	}
	// Check if dialogue is finished AND if entity is a shop to open it
	if (index >= limit && entity->getType() == EnemyType::SHOP) {
		result.status = TalkStatus::OPEN_SHOP;
		return result;
	}
	// Get the line
	auto line = _dialogue_manager.getLine(entity_id, "talk_" + std::to_string(line_number));
	if (!line) {
		result.status = TalkStatus::NO_DIALOGUE;
		return result;
	}
	int new_index = index;
	// Set the next dialogue
	if (advance) {
		player->setDialogueIndex(entity_id, line_number);
		new_index = line_number;
	}
	// Write the data
	result.status = TalkStatus::OK;
	result.text = *line;
	result.has_more = new_index < limit;

	return result;
}


// ===========
// = PRIVATE =
// ===========
bool				GasterManager::isConditionMet(const Player& player, const DialogueStage& stage) const {
	if (stage.quest_id.empty())
		return true;

	QuestState state = player.getQuestStatut(stage.quest_id);
	if (stage.condition == QuestStage::HAVE)
		return state != QuestState::NOT_FOUND;
	else if (stage.condition == QuestStage::COMPLETED)
		return state == QuestState::COMPLETED;

	return false;

}


int					GasterManager::getTalkLimit(const Player& player, const std::vector<DialogueStage>& stages) const {
	int		limit = 0;

	for (size_t i = 0; i < stages.size(); i++) {
		limit = stages[i].last_stage;
		// last stage
		if (i + 1 == stages.size())
			break;
		// condition no met, stay in the stage
		if (!isConditionMet(player, stages[i]))
			break;
	}

	return limit;
}

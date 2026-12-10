/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gaster_manager.cpp                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/05 14:39:30 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/10 10:57:08 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <chrono>
# include <cstddef>
# include <memory>
# include <optional>
# include <stdexcept>
# include <utility>
# include <string>
# include <unordered_map>
# include <vector>
# include <nlohmann/json.hpp>

# include "base_class/rooms/Room.hpp"
# include "base_class/entities/Player.hpp"
# include "base_class/entities/Entity.hpp"
# include "base_class/entities/Enemy.hpp"
# include "base_class/entities/Boss.hpp"
# include "base_class/entities/NPC.hpp"
# include "base_class/entities/NPCShop.hpp"
# include "base_class/items/Item.hpp"
# include "base_class/items/ItemWeapon.hpp"
# include "base_class/items/ItemKey.hpp"
# include "base_class/items/ItemConsumable.hpp"
# include "core/CombatManager.hpp"
# include "core/CombatTypes.hpp"
# include "core/QuestManager.hpp"
# include "core/DialogueManager.hpp"
# include "core/CombatManager.hpp"
# include "server/manager/GasterManager.hpp"
# include "config/WorldConfig.hpp"
# include "config/WorldState.hpp"
# include "config/Enums.hpp"
# include "config/config_messages.h"
# include "utils/utils.h"


# define MIN_PRESS_DELAY_IN_MS	50
# define FRAME_TIME_IN_MS	200


// ============================================================================
// =====================         HELPER      ==================================
// ============================================================================
static void	logCombatEnemyDamage(int old_player_hp, Player* player, Entity* entity) {
	int enemy_damage = old_player_hp - player->getHealth();
	if (enemy_damage > 0)
		print_log("GasterManager", logCombatEnemyHit(entity->getName(), player->getName(), enemy_damage, player->getHealth(), player->getMaxHealth()));
	else
		print_log("GasterManager", logCombatEnemyMissed(entity->getName(), player->getName()));
}


// ============================================================================
// =====================       CONSTRUCTOR      ===============================
// ============================================================================
GasterManager::GasterManager(WorldConfig& world_data):
	_world_data(world_data),
	_quest_manager(_world_data.quests),
	_dialogue_manager(_world_data.entities),
	_combat_manager(_dialogue_manager),
	_shop_manager() {

		// Create all the objects
		createRoom();
		createEntities();
		// Fill the rooms data
		fillRoomsData();
	}


// ============================================================================
// =========================       PUBLIC      ================================
// ============================================================================
// CREATE PLAYER
void	GasterManager::createPlayer(const std::string& player_name) {
	// Get the spawn zone
	Room* spawn = _world_state.rooms["spawn"].get();

	// Create the player
	auto new_player = std::make_unique<Player>(player_name);

	// Place the player in the spawn
	new_player->setZone(spawn->getID());
	Player* player = new_player.get();
	_world_state.players[player_name] = std::move(new_player);
	spawn->addPlayer(player);

	print_log("GasterManager", SuccessPlayerSpawned(player_name, _world_state.players[player_name]->getZone()));

	// Give the player the default quests
	_quest_manager.addDefaultQuests(*player);

	std::string default_quests_list;
	for (const auto& quest : player->getCurrentQuests())
		default_quests_list += quest + ", ";
	// remove the last ", "
	if (default_quests_list.size() >= 2) {
		default_quests_list.pop_back();
		default_quests_list.pop_back();
	}

	print_log("GasterManager", SuccessAddDefaultQuest(player_name, default_quests_list));

	// Create and equip the starting weapon on the player
	std::string name_player = player_name;
	Item* weapon = createStartingWeapon(name_player);
	player->setEquippedWeapon(weapon);

	print_log("GasterManager", SuccessAddDefaultWeapon(player_name, weapon->getID()));
}


bool	GasterManager::reconnectPlayer(const std::string &player_name) {
	auto it = _world_state.old_players.find(player_name);
	if (it == _world_state.old_players.end()) {
		print_log_error("GasterManager", errCantFindPlayer(player_name));
		return false;
	}

	_world_state.players[player_name] = std::move(_world_state.old_players[player_name]);
	_world_state.old_players.erase(player_name);
	print_log("GasterManager", logReconnectPlayer(player_name));

	Player* player = _world_state.players[player_name].get();


	Room* old_room = getRoom(player->getZone());

	Room* spawn = getRoom("spawn");
	if (old_room)
		old_room->addPlayer(player);
	else {
		spawn->addPlayer(player);
		player->setZone(spawn->getID());
	}

	return true;
}


// --- DISCONNECTING ---
bool	GasterManager::disconnectPlayer(const std::string &player_name) {
	// A client who leaves before choosing a username has no player to remove.
	if (player_name.empty()) {
		return false;
	}

	Player* player = getPlayer(player_name);
	if (!player) {	// already logged by getPlayer()
		return false;
	}

	// remove player from the zone
	Room* player_room = getRoom(player->getZone());
	if (player_room)
		player_room->popPlayer(player->getName());

	// if in battle, stop it
	if (_combat_lists.find(player_name) != _combat_lists.end())
		finishCombat(player_name);

	// store the player (if he wants to reconnect later)
	_world_state.old_players[player->getName()] = std::move(_world_state.players[player_name]);
	_world_state.players.erase(player_name);
	print_log("GasterManager", logDisconnectPlayer(player_name));
	return true;
}


bool	GasterManager::deletePlayer(const std::string &player_name) {
	auto it = _world_state.old_players.find(player_name);
	if (it == _world_state.old_players.end()) {
		print_log_error("GasterManager", errCantFindPlayer(player_name));
		return false;
	}

	// erase a player (goodbye, old friend)
	_world_state.old_players.erase(player_name);
	print_log("GasterManager", logErasePlayer(player_name));
	return true;
}


// ============================================================================
// ===================      COMMANDS - GETTER      ============================
// ============================================================================
// * Get a formatted list of players in game. *
const std::string	GasterManager::getListOfPlayers() const {
	std::string	list_players = "[";

	int	nb_players = 0;
	for (const auto& it : _world_state.players) {
		list_players += it.first + ", ";
		nb_players++;
	}

	if (nb_players == 0) {
		list_players = "[]";
	}
	else {
		list_players.pop_back();
		list_players.pop_back();
		list_players += "]";
	}

	return "Players Connected: " + std::to_string(nb_players) + ": " + list_players;
}


// * Get the data of the current room of the player.*
const std::string	GasterManager::getRoomData(const std::string& player_name, bool add_details) const {
	// Get the zone of the player
	std::string zone_player = getPlayerRoom(player_name);
	if (zone_player.empty())
		return "";

	return _world_state.rooms.at(zone_player)->getRoomData(add_details);
}


// * Get the room of of the player.*
const std::string	GasterManager::getPlayerRoom(const std::string& player_name) const {
	// Find the player
	const Player* player = getPlayer(player_name);
	if (!player)
		return "";

	// Get the room of the player
	const std::string& zone_player = player->getZone();
	if (zone_player.empty() || _world_state.rooms.find(zone_player) == _world_state.rooms.end()) {
		print_log_error("GasterManager", errCantFindPlayerZone(player_name));
		return "";
	}
	return zone_player;
}


const std::string	GasterManager::getPlayerStatus(const std::string &player_name) const {
	const Player* player = getPlayer(player_name);
	if (!player)
		return "";

	std::string result = std::to_string(player->getHealth()) + "/" + std::to_string(player->getMaxHealth()) + " HP | ";
	result += std::to_string(player->getDefense()) + " defense";

	return result;
}


// ============================================================================
// ===================      COMMANDS - MOVEMENTS      =========================
// ============================================================================
// *Move a player to a direction. Take a player name and a Direction.*
ReturnState			GasterManager::movePlayer(const std::string& player_name, const Direction direction) {
	// Get player
	Player* player = getPlayer(player_name);
	if (!player) {	// already logged by getPlayer()
		return ReturnState::PLAYER_NOT_FOUND;
	}

	// Get the zone of the player
	// Copy (not a reference): the zone of the player changes when he moves, we need the old one for the log
	const std::string zone_player = player->getZone();
	auto room_it = _world_state.rooms.find(zone_player);
	if (zone_player.empty() || room_it == _world_state.rooms.end())  {
		print_log_error("GasterManager", errCantGetPlayerRoom(player->getName()));
		return ReturnState::ROOM_NOT_FOUND;
	}

	// Get the direction
	Room* current_room = room_it->second.get();
	Room* new_room = current_room->getFromDirection(direction);
	if (!new_room) {
		print_log_warn("GasterManager", errBadMovement(player_name, zone_player, direction_to_string(direction)));
		return ReturnState::ROOM_NOT_FOUND;
	}

	// Move the player
	current_room->popPlayer(player_name);
	new_room->addPlayer(player);
	player->setZone(new_room->getID());

	print_log("GasterManager", SuccessPlayerMoved(player_name, current_room->getName(), new_room->getName()));
	return ReturnState::VALID;
}


// ============================================================================
// ===================      COMMANDS - DIALOGUE      ==========================
// ============================================================================
// * Get the dialogue line and send it to the client. *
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


// ============================================================================
// ===================      COMMANDS - ITEMS         ==========================
// ============================================================================
// * Take a requested item and put in player inventory. *
ReturnState			GasterManager::takeItem(const std::string& player_name, const std::string& item_name) {
	// Get the player
	Player*	player = getPlayer(player_name);
	if (!player) {	// already logged by getPlayer()
		return ReturnState::PLAYER_NOT_FOUND;
	}

	// Get the room of the player
	Room* player_room = getRoom(player->getZone());
	if (!player_room) {
		print_log_error("GasterManager", errCantGetPlayerRoom(player->getName()));
		return ReturnState::ROOM_NOT_FOUND;
	}

	// Get the item requested
	Item* item = player_room->findItemByName(item_name);
	if (!item) {
		print_log_warn("GasterManager", errItemNotInRoom(player_name, item_name));
		return ReturnState::ITEM_NOT_IN_PLAYER_ROOM;
	}

	// Pop item from the room
	Item* item_room = player_room->popItem(item->getUniqueID());

	// Add to inventory
	player->addItemToInventory(item_room);
	return ReturnState::VALID;
}


// * Drop a requested item and put in player inventory. *
ReturnState			GasterManager::dropItem(const std::string& player_name, const std::string& item_name) {
	// Get the player
	Player*	player = getPlayer(player_name);
	if (!player) {	// already logged by getPlayer()
		return ReturnState::PLAYER_NOT_FOUND;
	}

	// Get the room of the player
	Room* player_room = getRoom(player->getZone());
	if (!player_room) {
		print_log_error("GasterManager", errCantGetPlayerRoom(player->getName()));
		return ReturnState::ROOM_NOT_FOUND;
	}

	// Get the item requested
	std::optional<ItemID> item_id = player->getItemIdByName(item_name);
	if (!item_id) {
		print_log_warn("GasterManager", errItemNotInInventory(player_name, item_name));
		return ReturnState::ITEM_NOT_IN_PLAYER_INVENTORY;
	}

	// Pop item from player inventory
	Item *item_player = player->popItemFromInventory(*item_id);
	if (!item_player) {
		print_log_warn("GasterManager", errItemNotInInventory(player_name, item_name));
		return ReturnState::ITEM_NOT_IN_PLAYER_INVENTORY;
	}

	// Add to the room
	player_room->placeItem(item_player);
	return ReturnState::VALID;
}


// * Get the inventory of a player. *
const std::string	GasterManager::getPlayerInventory(const std::string& player_name, bool add_details) const {
	const Player* player = getPlayer(player_name);
	if (!player)
		return "Player not found";

	return player->getItemInInventory(add_details);
}


// * Equip a new weapon (switch with the current one and place it in the player inventory). *
ReturnState			GasterManager::equipNewWeapon(const std::string &player_name, const std::string &item_name) {
	Player* player = getPlayer(player_name);
	if (!player) {	// already logged by getPlayer()
		return ReturnState::PLAYER_NOT_FOUND;
	}

	std::optional<ItemID> item_id = player->getItemIdByName(item_name);
	if (item_id == std::nullopt) {
		print_log_warn("GasterManager", errItemNotInInventory(player_name, item_name));
		return ReturnState::ITEM_NOT_IN_PLAYER_INVENTORY;
	}
	Item* item = player->getItem(*item_id);

	if (item->getType() != ItemType::WEAPON) {
		print_log_warn("GasterManager", errItemNotWeapon(player_name, item_name));
		return ReturnState::ITEM_NOT_WEAPON;
	}

	Item* old_player_item = player->getEquippedWeapon();
	player->setEquippedWeapon(item);
	player->removeItemFromInventory(item->getUniqueID());
	player->addItemToInventory(old_player_item);

	return ReturnState::VALID;
}


const std::string	GasterManager::getItemStat(const std::string &player_name, const std::string &item_name, bool in_shop) {
	Player* player = getPlayer(player_name);
	if (!player)
		return "";

	std::string result = "";

	// In a shop: look in the shop stock first (the item is not an instance yet, so read the config).
	// If it is not found there, result stays empty and we look in the inventory below.
	if (in_shop) {
		NPCShop* npc_shop = nullptr;
		const auto it_shop = _world_state.entities.find(player->getCurrentShop());
		if (it_shop != _world_state.entities.end())
			npc_shop = dynamic_cast<NPCShop*>(it_shop->second.get());

		if (!npc_shop)
			print_log_warn("GasterManager", errEntityNotShop(player->getCurrentShop()));
		else {
			// The shop stock is indexed by config id
			const auto& stock_list = npc_shop->getShopList();
			const auto it_stock = stock_list.find(item_name);
			const auto it_config = _world_data.items.find(item_name);

			if (it_stock != stock_list.end() && it_config != _world_data.items.end()) {
				const ItemConfig& item = it_config->second;

				result = "name: \"" + item.name + "\" | ";
				result += "description: | \"" + item.description + "\" | ";
				result += "type: " + item_type_to_string(item.type) + " | ";

				if (item.type == ItemType::WEAPON) {
					if (item.name == "Ultimate Sword")
						result += "damage: ? | ";
					else
						result += "damage: " + std::to_string(item.damage) + " | ";

					if (item.bonus_min > 0) {
						result += "(bonus_min: " + std::to_string(item.bonus_min) + " | ";
						result += "bonus_max: " + std::to_string(item.bonus_max) + ") | ";
					}
				}
				else if (item.type == ItemType::CONSUMABLE)
					result += "+ " + std::to_string(item.hp) + " HP | ";

				result += "price: " + std::to_string(it_stock->second) + "$";
			}
		}
	}

	// Not found in the shop (or not in a shop): look in the player inventory
	if (result.empty()) {
		std::optional<ItemID> item_id = player->getItemIdByName(item_name);
		if (item_id == std::nullopt) {
			print_log_warn("GasterManager", errCantFindItem(item_name));
			return "";
		}

		result = player->getItemStats(*item_id);
	}

	return result;
}


// ============================================================================
// ===================      COMMANDS - COMBATS       ==========================
// ============================================================================
void						GasterManager::closeEnemyTurn(CombatProgress &combat) {
	// Only read the result here (no erase). The combat really ends when the queue is empty.
	combat.end_status = _combat_manager.getCombatStatus(combat.player, combat.entity);

	if (combat.end_status == CombatStatus::NOTHING) {
		combat.messages.push(_combat_manager.getCombatStats(combat.player, combat.entity));
		combat.messages.push(_dialogue_manager.getNeutralDialogue(combat.entity->getID()));
		combat.messages.push("- Your turn -");
	}

	else if (combat.end_status == CombatStatus::PLAYER_LOSE)
		combat.messages.push("You lose the combat.");

	else
		combat.messages.push("You won the combat.");
}


// * Called at each turn of the server loop. Make the enemies play and return the messages to send. *
std::vector<CombatMessage>	GasterManager::updateCombats() {
	std::vector<CombatMessage> result;

	// no combat
	if (_combat_lists.empty())
		return result;

	// Copy the names first: checkCombatStatus() can erase a combat from _combat_lists,
	// and erasing while looping on the map would invalidate the loop.
	std::vector<std::string> player_names;

	// go throught each combat
	for (const auto& it : _combat_lists)
		player_names.push_back(it.first);

	// start the clock
	const auto now = std::chrono::steady_clock::now();

	// find the combat with the player name
	for (const std::string& name : player_names) {
		auto it = _combat_lists.find(name);
		if (it == _combat_lists.end())
			continue;

		// get the combat stats
		CombatProgress& combat = it->second;

		// question over
		if (combat.turn == CombatTurn::PLAYER && combat.context.answer_deadline && now >= *combat.context.answer_deadline) {
			CombatMessage message1;
			message1.player_name = name;
			message1.text = "Time is over";
			result.push_back(message1);

			CombatMessage message2;
			message2.player_name = name;
			message2.text = changeCombatWhoTurn(name, CombatTurn::ENTITY);
			result.push_back(message2);
			continue;
		}

		// mini game over
		else if (combat.turn == CombatTurn::PLAYER && combat.context.minigame_deadline && now >= combat.context.minigame_deadline) {
			combat.context.minigame_deadline.reset();

			CombatMessage minigame_message;
			minigame_message.text = COMBAT_MINIGAME_END;
			minigame_message.player_name = name;
			result.push_back(minigame_message);

			CombatMessage resolve_message;
			resolve_message.text = _combat_manager.resolveMinigame(combat.entity, combat.context);
			resolve_message.player_name = name;
			result.push_back(resolve_message);

			if (combat.context.finish_combat) {
				std::string raw_reward_msg;
				trySpare(name, raw_reward_msg);

				CombatMessage finish_message;
				finish_message.text = _combat_manager.completeMinigame(combat.entity, combat.context);
				finish_message.player_name = name;
				result.push_back(finish_message);

				CombatMessage reward_message;
				reward_message.text = (!raw_reward_msg.empty()) ? raw_reward_msg : "GG";
				reward_message.player_name = name;
				result.push_back(reward_message);

				CombatMessage combat_finish_message;
				combat_finish_message.text = ACT_SUCCESS_SPARE;
				combat_finish_message.player_name = name;
				combat_finish_message.combat_over = true;
				result.push_back(combat_finish_message);

				finishCombat(name);

				continue;
			}

			CombatMessage change_turn;
			change_turn.text = changeCombatWhoTurn(name, CombatTurn::ENTITY);
			change_turn.player_name = name;
			result.push_back(change_turn);

			continue;
		}

		// Nothing to do if it's the player turn or if the delay is not over
		else if (combat.turn != CombatTurn::ENTITY || now < combat.next_action_time)
			continue;

		// animation of mini games
		else if (combat.context.next_frame && combat.messages.empty()) {
			if (combat.context.next_frame > now)
				continue;

			combat.context.next_frame = now + std::chrono::milliseconds(FRAME_TIME_IN_MS);

			CombatMessage frame;
			frame.player_name = name;
			frame.silent = true;
			frame.text = _combat_manager.nextFrame(combat.entity, combat.context);
			result.push_back(frame);

			if (!combat.context.next_frame) {
				CombatMessage combat_resume;
				combat_resume.player_name = name;
				combat_resume.text = COMBAT_MINIGAME_END;
				result.push_back(combat_resume);

				// damage
				int player_hp_before = combat.player->getHealth();
				InputResult input_result = _combat_manager.enemyResolve(combat.player, combat.entity, combat.context, std::nullopt);

				if (!input_result.messages.empty()) {
					for (const std::string& msg : input_result.messages)
						combat.messages.push(msg);
				}

				logCombatEnemyDamage(player_hp_before, combat.player, combat.entity);


				closeEnemyTurn(combat);
			}

			continue;
		}

		// The queue is empty: the enemy plays and we fill the queue with what happened
		else if (combat.messages.empty()) {
			int player_hp_before = combat.player->getHealth();

			// wait for the player input for an action
			if (combat.waiting_input) {
				// player still have time to perform his action
				if (now < combat.deadline)
					continue;

				// get the input result (std::nullopt mean the player didn´t respond)
				InputResult input_result = _combat_manager.enemyResolve(combat.player, combat.entity, combat.context, std::nullopt);
				// put each result in the combat messages queue
				if (!input_result.messages.empty()) {
					for (const std::string& msg : input_result.messages)
						combat.messages.push(msg);
				}
				combat.waiting_input = false;
				// get the damage of enemy
				logCombatEnemyDamage(player_hp_before, combat.player, combat.entity);

				closeEnemyTurn(combat);
			}

			// do the enemy action
			else {
				// get the enemy action
				EnemyTurnResult turn_result = _combat_manager.enemyTurn(combat.player, combat.entity, combat.context);

				// put each results of the action in the queue
				for (const std::string& msg : turn_result.messages)
					combat.messages.push(msg);

				// complex turn: enemy wait for player action
				if (turn_result.waiting_input) {
					combat.waiting_input = true;
					combat.input_time_limit = turn_result.time_limit;
				}
				// simple turn: enemy deal damage to the player
				else if (!combat.context.next_frame) {
					// get the damage of enemy
					logCombatEnemyDamage(player_hp_before, combat.player, combat.entity);

					closeEnemyTurn(combat);
				}
			}
		}

		// Send only ONE message, then wait for the delay before the next one
		if (combat.messages.empty())
			continue;

		CombatMessage message;
		message.player_name = name;
		message.text = combat.messages.front();
		combat.messages.pop();
		combat.next_action_time = now + COMBAT_CLOCK_DELAY;

		// Queue empty: it was the last message
		if (combat.messages.empty()) {
			// combat continue
			if (combat.waiting_input)	// waiting for player input (turn of enemy)
				combat.deadline = now + combat.input_time_limit;

			else if (combat.context.next_frame)
				combat.context.next_frame = now + std::chrono::milliseconds(FRAME_TIME_IN_MS);

			else if (combat.end_status == CombatStatus::NOTHING) // turn of player
				combat.turn = CombatTurn::PLAYER;

			// finish the combat
			else {
				message.combat_over = true;
				result.push_back(message);
				std::string	unused_rewards;
				checkCombatStatus(name, unused_rewards);	// erase the combat: "combat" is not valid anymore!
				continue;
			}
		}
		result.push_back(message);
	}

	return result;
}


// * Check if the requested enemy is a enemy and launch the combat. *
ReturnState					GasterManager::isEnemyType(const std::string& player_name, const std::string& entity_id) {
	Player* player = getPlayer(player_name);
	if (!player) {	// already logged by getPlayer()
		return ReturnState::PLAYER_NOT_FOUND;
	}

	Entity* entity = getEntity(entity_id);
	if (!entity) {
		// already logged by getEntity()
		return ReturnState::ENTITY_NOT_FOUND;
	}

	// Get the room of the player
	Room* player_room = getRoom(player->getZone());
	if (!player_room) {
		print_log_error("GasterManager", errCantGetPlayerRoom(player->getName()));
		return ReturnState::ROOM_NOT_FOUND;
	}

	// Check if entity is in player room
	Entity* entity_in_room = player_room->getEntity(entity->getName());
	if (!entity_in_room) {
		print_log_warn("GasterManager", errEntityNotInRoom(player_name, entity->getName()));
		return ReturnState::ENTITY_NOT_IN_PLAYER_ROOM;
	}

	// check if the entity is enemy type
	if (entity_in_room->getType() != EnemyType::ENEMY) {
		print_log_warn("GasterManager", errEntityNotEnemy(player_name, entity->getName()));
		return ReturnState::ENTITY_NOT_ENEMY;
	}

	Enemy* enemy = dynamic_cast<Enemy*>(entity_in_room);
	if (enemy && enemy->hasBeenSpared()) {
		print_log_warn("GasterManager", errEntityHasBeenSpared(player_name, entity->getName()));
		return ReturnState::ENTITY_SPARED;
	}

	if (entity_in_room->inCombat()) {
		print_log_warn("GasterManager", errEntityAlreadyInCombat(player_name, entity->getName()));
		return ReturnState::ENTITY_ALREADY_IN_BATTLE;
	}

	CombatProgress combat_progress;
	combat_progress.entity = entity;
	combat_progress.player = player;
	combat_progress.turn = CombatTurn::PLAYER;
	_combat_lists[player->getName()] = combat_progress;
	print_log("GasterManager", SuccessCombatStarted(player_name, entity_id));

	return ReturnState::VALID;
}


// * Init a combat with a player and an entity. *
const std::string			GasterManager::initCombat(const std::string &player_name) {
	const auto it = _combat_lists.find(player_name);
	if (it == _combat_lists.end()) {
		print_log_warn("GasterManager", errCombatNotStarted(player_name));
		return "";
	}

	return _combat_manager.initCombat(it->second.player, it->second.entity);
}


// * Get the combat status of a current combat. *
const std::string			GasterManager::getCombatStatus(const std::string &player_name) {
	const Player* player = getPlayer(player_name);
	if (!player)
		return "";

	const auto it = _combat_lists.find(player_name);
	if (it == _combat_lists.end()) {
		print_log_warn("GasterManager", errCombatNotStarted(player_name));
		return "";
	}

	return _combat_manager.getCombatStats(it->second.player, it->second.entity);
}


const std::string			GasterManager::getConsumableItemsList(const std::string &player_name) {
	const auto it = _combat_lists.find(player_name);
	if (it == _combat_lists.end()) {
		print_log_warn("GasterManager", errCantAttackNoCombat(player_name));
		return "";
	}

	return it->second.player->getConsumableInInventory();
}


const std::string			GasterManager::useConsumableItem(const std::string &player_name, const std::string &item_name) {
	const auto it = _combat_lists.find(player_name);
	if (it == _combat_lists.end()) {
		print_log_warn("GasterManager", errCantAttackNoCombat(player_name));
		return "";
	}

	std::optional<ItemID> item_id = it->second.player->getItemIdByName(item_name);
	if (item_id == std::nullopt) {
		print_log_warn("GasterManager", errCantFindItem(item_name));
		return "";
	}

	Item* item = it->second.player->getItem(*item_id);

	if (!it->second.player->checkItemInInventory(item->getUniqueID())) {
		print_log_warn("GasterManager", errItemNotInInventory(player_name, item_name));
		return "";
	}

	int hp_gained = item->getHP();
	it->second.player->setHealth(std::clamp(it->second.player->getHealth() + hp_gained, 0, it->second.player->getMaxHealth()));
	it->second.player->removeItemFromInventory(item->getUniqueID());
	print_log("GasterManager", logCombatItemUsed(player_name, item_name, hp_gained));
	return "You used " + item_name + ". You gained +" + std::to_string(hp_gained) + " HP.";
}


// * Make the player attack the entity. *
const std::string			GasterManager::combatPlayerAttack(const std::string &player_name) {
	const auto it = _combat_lists.find(player_name);
	if (it == _combat_lists.end()) {
		print_log_warn("GasterManager", errCantAttackNoCombat(player_name));
		return "";
	}

	Entity* entity = it->second.entity;
	int entity_hp_before = entity->getHealth();
	std::string result = _combat_manager.playerBasicAttack(it->second.player, entity);
	print_log("GasterManager", logCombatPlayerHit(player_name, entity->getName(), entity_hp_before - entity->getHealth(), entity->getHealth(), entity->getMaxHealth()));
	return result;
}


const std::string			GasterManager::combatEnemyAttack(const std::string &player_name) {
	const auto it = _combat_lists.find(player_name);
	if (it == _combat_lists.end()) {
		print_log_warn("GasterManager", errCantAttackNoCombat(player_name));
		return "";
	}

	return _combat_manager.enemyBasicAttack(it->second.player, it->second.entity);
}


// * Check if a combat is finished. *
CombatStatus				GasterManager::checkCombatStatus(const std::string &player_name, std::string& rewards_msg) {
	const auto it = _combat_lists.find(player_name);
	if (it == _combat_lists.end()) {
		print_log_warn("GasterManager", errCantCheckNoCombat(player_name));
		return CombatStatus::NOTHING;
	}

	// Get the result of the combat
	CombatStatus result = _combat_manager.getCombatStatus(it->second.player, it->second.entity);

	bool flag = false;
	if (result == CombatStatus::PLAYER_LOSE) {
		it->second.entity->setHealth(it->second.entity->getMaxHealth());		// fill entity with max hp
		it->second.entity->setCombat(false);	// the enemy can be fought again
		// respawn player
		print_log("GasterManager", logCombatLost(player_name, it->second.entity->getName()));
		respawnPlayer(it->second.player);
		flag = true;
	}
	else if (result == CombatStatus::ENTITY_LOSE) {
		Enemy* enemy = dynamic_cast<Enemy*>(it->second.entity);
		if (enemy)
			rewards_msg = _combat_manager.rewardsPlayer(it->second.player, enemy);

		std::string entity_id = it->second.entity->getID();
		print_log("GasterManager", logCombatWon(player_name, it->second.entity->getName(), rewards_msg));
		deleteEntity(it->second.entity);
		print_log("GasterManager", SuccessEntityDeleted(entity_id));
		flag = true;
	}
	if (flag) {
		_combat_manager.finishCombat(it->second.player);
		_combat_lists.erase(it);
	}
	return result;
}


bool						GasterManager::tryFlee(const std::string &player_name) {
	const auto it = _combat_lists.find(player_name);
	if (it == _combat_lists.end()) {
		print_log_warn("GasterManager", errCantAttackNoCombat(player_name));
		return false;
	}

	bool fled = _combat_manager.tryFlee(it->second.player, it->second.entity);
	print_log("GasterManager", logCombatFlee(player_name, it->second.entity->getName(), fled));
	return fled;
}


bool						GasterManager::trySpare(const std::string &player_name, std::string& rewards_msg) {
	const auto it = _combat_lists.find(player_name);
	if (it == _combat_lists.end()) {
		print_log_warn("GasterManager", errCantAttackNoCombat(player_name));
		return false;
	}

	if (!_combat_manager.trySpare(it->second.entity)) {
		print_log("GasterManager", logCombatSpare(player_name, it->second.entity->getName(), false));
		return false;
	}
	print_log("GasterManager", logCombatSpare(player_name, it->second.entity->getName(), true));

	// Spared: give the rewards now (the enemy is flagged as spared, so the bonus applies)
	Enemy* enemy = dynamic_cast<Enemy*>(it->second.entity);
	if (enemy)
		rewards_msg = _combat_manager.rewardsPlayer(it->second.player, enemy);
	return true;
}


void						GasterManager::finishCombat(const std::string &player_name) {
	const auto it = _combat_lists.find(player_name);
	if (it == _combat_lists.end()) {
		print_log_warn("GasterManager", errCantAttackNoCombat(player_name));
		return;
	}

	Enemy* enemy = dynamic_cast<Enemy*>(it->second.entity);
	if (enemy) {
		enemy->changeAttackedState(false);
		enemy->setCanBeSparedState(false);
	}

	it->second.entity->setHealth(it->second.entity->getMaxHealth());
	it->second.entity->setCombat(false);	// the enemy can be fought again
	print_log("GasterManager", logCombatEnded(player_name, it->second.entity->getName()));
	_combat_manager.finishCombat(it->second.player);
	_combat_lists.erase(it);
}


ActReturn					GasterManager::combatAct(const std::string &player_name, const std::string& action) {
	ActReturn result = {};
	result.message = "";

	const auto it = _combat_lists.find(player_name);
	if (it == _combat_lists.end()) {
		print_log_warn("GasterManager", errCantAttackNoCombat(player_name));
		return result;
	}

	result = _combat_manager.enemyAct(it->second.entity, it->second.context, action);
	print_log("GasterManager", logCombatAct(player_name, it->second.entity->getName(), action));

	return result;
}


bool						GasterManager::isWaitingInput(const std::string &player_name) const {
	const auto it = _combat_lists.find(player_name);
	if (it == _combat_lists.end()) {
		print_log_warn("GasterManager", errCantAttackNoCombat(player_name));
		return false;
	}

	if (it->second.waiting_input && it->second.messages.empty())
		return true;

	return false;
}


bool						GasterManager::isInMinigame(const std::string &player_name) const {
	const auto it = _combat_lists.find(player_name);
	if (it == _combat_lists.end()) {
		print_log_warn("GasterManager", errCantAttackNoCombat(player_name));
		return false;
	}

	return it->second.context.minigame_deadline.has_value() || it->second.context.next_frame;
}


void						GasterManager::addMinigamePress(const std::string &player_name) {
	const auto it = _combat_lists.find(player_name);
	if (it == _combat_lists.end()) {
		print_log_warn("GasterManager", errCantAttackNoCombat(player_name));
		return;
	}

	if (it->second.context.next_frame) {
		_combat_manager.jump(it->second.entity, it->second.context);
		return;
	}

	const auto now = std::chrono::steady_clock::now();
	if (now - it->second.context.last_press >= std::chrono::milliseconds(MIN_PRESS_DELAY_IN_MS)) {
		it->second.context.space_pressed++;
	}
	it->second.context.last_press = now;
}


CombatTurn					GasterManager::getCombatWhoTurn(const std::string &player_name) {
	const auto it = _combat_lists.find(player_name);
	if (it == _combat_lists.end()) {
		print_log_warn("GasterManager", errCantAttackNoCombat(player_name));
		return CombatTurn::NONE;
	}

	return it->second.turn;
}


std::vector<std::string>	GasterManager::combatEnemyInput(const std::string &player_name, const std::string &input) {
	std::vector<std::string> result;

	auto it = _combat_lists.find(player_name);
	if (it == _combat_lists.end()) {
		print_log_warn("GasterManager", errCantAttackNoCombat(player_name));
		return result;
	}

	CombatProgress& combat = it->second;
	int old_player_hp = combat.player->getHealth();

	// Get the input result of the player
	InputResult input_result = _combat_manager.enemyResolve(combat.player, combat.entity, combat.context, input);

	// bad input
	if (!input_result.finished)
		return input_result.messages;

	// get the inputs and end the turn
	for (const std::string& msg : input_result.messages)
		combat.messages.push(msg);

	combat.waiting_input = false;

	logCombatEnemyDamage(old_player_hp, combat.player, combat.entity);
	closeEnemyTurn(combat);

	return result;
}


const std::string			GasterManager::changeCombatWhoTurn(const std::string &player_name, CombatTurn turn, std::chrono::milliseconds extra_delay) {
	const auto it = _combat_lists.find(player_name);
	if (it == _combat_lists.end()) {
		print_log_warn("GasterManager", errCantAttackNoCombat(player_name));
		return "";
	}

	if (turn == CombatTurn::ENTITY || turn == CombatTurn::NONE) {
		it->second.turn = CombatTurn::ENTITY;
		it->second.next_action_time = std::chrono::steady_clock::now() + COMBAT_CLOCK_DELAY + extra_delay;
		it->second.context.pending_question.reset();
		it->second.context.answer_deadline.reset();
		return "- Turn of " + it->second.entity->getName() + " -";
	}

	it->second.turn = CombatTurn::PLAYER;
	return "Your turn";
}


// ============================================================================
// ===================      COMMANDS - SHOP       =============================
// ============================================================================
const std::string	GasterManager::enterShop(const std::string &player_name, const std::string& entity_id) {
	Player* player = getPlayer(player_name);
	if (!player)
		return "";

	player->setCurrentShop(entity_id);
	return _dialogue_manager.getGreetingsShopDialogue(entity_id);
}


const std::string	GasterManager::getShopItemsList(const std::string& player_name) const {
	const Player* player = getPlayer(player_name);
	if (!player)
		return "";

	std::string shop_id = player->getCurrentShop();
	const auto& it = _world_state.entities.find(shop_id);
	if (it == _world_state.entities.end()) {
		print_log_error("GasterManager", errCantFindEntity(shop_id));
		return "";
	}

	NPCShop* npc_shop = dynamic_cast<NPCShop*>(it->second.get());
	if (!npc_shop) {
		print_log_warn("GasterManager", errEntityNotShop(shop_id));
		return "";
	}

	return _shop_manager.formatNpcShopMap(npc_shop, _world_data.items);
}


ReturnState			GasterManager::buyItem(const std::string &player_name, const std::string& item_id) {
	Player* player = getPlayer(player_name);
	if (!player)
		return ReturnState::PLAYER_NOT_FOUND;

	std::string shop_id = player->getCurrentShop();
	const auto& it = _world_state.entities.find(shop_id);
	if (it == _world_state.entities.end()) {
		print_log_error("GasterManager", errCantFindEntity(shop_id));
		return ReturnState::ENTITY_NOT_FOUND;
	}

	NPCShop* npc_shop = dynamic_cast<NPCShop*>(it->second.get());
	if (!npc_shop) {
		print_log_warn("GasterManager", errEntityNotShop(shop_id));
		return ReturnState::ENTITY_NOT_SHOP;
	}

	if (!_shop_manager.doesHaveItem(npc_shop, item_id))
		return ReturnState::ITEM_NOT_FOUND;

	if (!_shop_manager.doesPlayerHaveMoney(npc_shop, player, item_id)) {
		print_log_warn("GasterManager", logPlayerNoMoney(player_name, item_id));
		return ReturnState::NO_MONEY;
	}


	Item* new_item = createItem(item_id);
	player->addItemToInventory(new_item);
	_shop_manager.buyObject(npc_shop, player, item_id);
	print_log("GasterManager", SuccessPlayerBought(player_name, item_id, shop_id));

	return ReturnState::VALID;
}


const std::string	GasterManager::leaveShop(const std::string &player_name) {
	Player* player = getPlayer(player_name);
	if (!player)
		return "";

	const std::string current_shop = player->getCurrentShop();
	player->setCurrentShop("");
	return _dialogue_manager.getLeaveShopDialogue(current_shop);

}


const std::string	GasterManager::getBuyOKmessage(const std::string &player_name) const {
	const Player* player = getPlayer(player_name);
	if (!player)
		return "";

	return _dialogue_manager.getBuyShopDialogue(player->getCurrentShop());
}


const std::string	GasterManager::getBuyNOmessage(const std::string &player_name) const {
	const Player* player = getPlayer(player_name);
	if (!player)
		return "";

	return _dialogue_manager.getNoMoneyShopDialogue(player->getCurrentShop());
}


const std::string	GasterManager::getPlayerMoney(const std::string &player_name) const {
	const Player* player = getPlayer(player_name);
	if (!player)
		return "";

	return std::to_string(player->getMoney()) + "$";
}


// ============================================================================
// ===================      COMMANDS - QUESTS        ==========================
// ============================================================================
// * Get the quests of a player. *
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


// * Get the name and description of a quest. *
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


// ============================================================================
// ===================           CHECKER      =================================
// ============================================================================
// * Check if the user exist, return true if yes. *
bool			GasterManager::checkIfUserExist(const std::string& username) const {
	return _world_state.players.find(username) != _world_state.players.end();
}


bool			GasterManager::checkIfPlayerExist(const std::string &player_name) const {
	return _world_state.old_players.find(player_name) != _world_state.old_players.end();
}

// ============================================================================
// =========================       PRIVATE      ===============================
// ============================================================================
// * Get a player (const). *
const Player*	GasterManager::getPlayer(const std::string& player_name) const {
	auto it = _world_state.players.find(player_name);
	if (it == _world_state.players.end()) {
		print_log_error("GasterManager", errCantFindPlayer(player_name));
		return nullptr;
	}
	return it->second.get();
}


// * Get a player. *
Player* 		GasterManager::getPlayer(const std::string& player_name) {
    return const_cast<Player*>(std::as_const(*this).getPlayer(player_name));
}


// * Get a room (const). *
const Room*		GasterManager::getRoom(const std::string& room_id) const {
	auto it = _world_state.rooms.find(room_id);
	if (it == _world_state.rooms.end()) {
		print_log_error("GasterManager", errCantFindRoom(room_id));
		return nullptr;
	}
	return it->second.get();
}


// * Get a room. *
Room*			GasterManager::getRoom(const std::string& room_id) {
	return const_cast<Room*>(std::as_const(*this).getRoom(room_id));
}


// * Get an entity (const). *
const Entity*	GasterManager::getEntity(const std::string& entity_id) const {
	auto it = _world_state.entities.find(entity_id);
	if (it == _world_state.entities.end()) {
		print_log_warn("GasterManager", errCantFindEntity(entity_id));
		return nullptr;
	}
	return it->second.get();
}


// * Get an entity. *
Entity*			GasterManager::getEntity(const std::string& entity_id) {
	return const_cast<Entity*>(std::as_const(*this).getEntity(entity_id));
}


// ============================================================================
// ==================       	DIALOGUES            ==========================
// ============================================================================
// * Check if condition is met to change stage of a dialogue. *
bool			GasterManager::isConditionMet(const Player& player, const DialogueStage& stage) const {
	if (stage.quest_id.empty())
		return true;

	QuestState state = player.getQuestStatut(stage.quest_id);
	if (stage.condition == QuestStage::HAVE)
		return state != QuestState::NOT_FOUND;
	else if (stage.condition == QuestStage::COMPLETED)
		return state == QuestState::COMPLETED;

	return false;

}


// * Get the dialogues limit of an entity. *
int				GasterManager::getTalkLimit(const Player& player, const std::vector<DialogueStage>& stages) const {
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


// ============================================================================
// ==================     COMMANDS - FOR GUI         ==========================
// ============================================================================
const std::string	GasterManager::getPlayerMoneyForGUI(const std::string &player_name) const {
	const Player* player = getPlayer(player_name);
	if (!player)
		return "";

	return std::to_string(player->getMoney());
}


// ============================================================================
// ==================       OBJECTS MANAGEMENTS      ==========================
// ============================================================================
// * Create the rooms and add them to the world state. *
void			GasterManager::createRoom() {
	for (const auto& [loc_id, loc] : _world_data.locations) {
		auto new_room = std::make_unique<Room>(
			loc_id, loc.name, loc.description, loc.tile_map, loc.special
		);
		_world_state.rooms[loc_id] = std::move(new_room);
	}
}


// * Create the entities and add them to the world state. *
void			GasterManager::createEntities() {
	for (const auto& [entity_id, entity] : _world_data.entities) {
		std::unique_ptr<Entity> new_entity;

		switch (entity.type) {
			case EnemyType::ENEMY:
				new_entity = std::make_unique<Enemy>(
					entity_id, entity.name, entity.description, entity.type, entity.hp);
				break;

			case EnemyType::BOSS:
				new_entity = std::make_unique<Boss>(
					entity_id, entity.name, entity.description, entity.type, entity.hp);
				break;

			case EnemyType::NPC:
				new_entity = std::make_unique<NPC>(
					entity_id, entity.name, entity.description, entity.type, entity.hp);
				break;

			case EnemyType::SHOP:
				new_entity = std::make_unique<NPCShop>(
					entity_id, entity.name, entity.description, entity.type, entity.hp);
				break;

			default:
					continue;
		}

		if (new_entity) {
			new_entity->setAttackValue(entity.attack);
			new_entity->setBehavior(entity.behavior);
			_world_state.entities[entity_id] = std::move(new_entity);

			Entity* entity_ptr = _world_state.entities[entity_id].get();
			if (entity_ptr->getType() == EnemyType::SHOP)
				fillShopNPC(entity_ptr);
		}
	}
}


// FILL OBJECTS
void			GasterManager::fillRoomsData() {
	for (const auto& [room_id, data] : _world_state.rooms) {
		auto loc = _world_data.locations.find(room_id);
		if (loc == _world_data.locations.end()) {
			continue;
		}
		const auto& config = loc->second;

		// Fill the exits
		for (const auto& [dir, target_id] : config.exits) {
			if (dir == Direction::NORTH) {
				data->setExitNorth(_world_state.rooms[target_id].get());
			}
			if (dir == Direction::SOUTH) {
				data->setExitSouth(_world_state.rooms[target_id].get());
			}
			if (dir == Direction::EAST) {
				data->setExitEast(_world_state.rooms[target_id].get());
			}
			if (dir == Direction::WEST) {
				data->setExitWest(_world_state.rooms[target_id].get());
			}
		}
		// Fill the items
		for (const auto& item : config.items) {
			Item* new_item = createItem(item);
			if (!new_item)
				throw std::runtime_error("Error when trying to create: \"" + item + "\".");
			data->placeItem(new_item);
		}
		// Fill entities
		for (const auto& entity : config.spawns) {
			Entity* entity_ptr = _world_state.entities[entity].get();
			data->addEntity(entity_ptr);
			entity_ptr->setZone(room_id);
		}
	}
}


void			GasterManager::fillShopNPC(Entity* entity) {
	NPCShop* npc_shop = dynamic_cast<NPCShop*>(entity);
	const auto& it = _world_data.entities.find(entity->getID());
	if (it == _world_data.entities.end())
		return;

	const auto& stock_shop = it->second.stock_shop;

	for (const auto& [item_id, price] : stock_shop)
		npc_shop->addItemToShop(item_id, price);
}


std::unique_ptr<Item>	GasterManager::buildItem(const std::string &item_id, const ItemConfig &item) {
	std::unique_ptr<Item> new_item;

	switch (item.type) {
		case ItemType::CONSUMABLE:
			new_item = std::make_unique<ItemConsumable>(
				item_id, item.name, item.description, item.type, item.damage, item.hp, item.bonus_min, item.bonus_max);
			break;

		case ItemType::KEY:
			new_item = std::make_unique<ItemKey>(
				item_id, item.name, item.description, item.type, item.damage, item.hp, item.bonus_min, item.bonus_max);
			break;

		case ItemType::WEAPON:
			new_item = std::make_unique<ItemWeapon>(
				item_id, item.name, item.description, item.type, item.damage, item.hp, item.bonus_min, item.bonus_max);
			break;

		default:
				return nullptr;
	}

	return new_item;
}


Item*			GasterManager::createItem(const std::string& item_id) {
	const auto& it = _world_data.items.find(item_id);
	if (it == _world_data.items.end()) {
		print_log_error("GasterManager", errCantFindItem(item_id));
		return nullptr;
	}

	std::unique_ptr<Item> new_item = buildItem(item_id, it->second);

	if (!new_item)
		return nullptr;

	Item* raw = new_item.get();
	_world_state.items[new_item->getUniqueID()] = std::move(new_item);
	return raw;
}


Item*			GasterManager::createStartingWeapon(std::string& player_name) {
	std::string item_id = player_name + "_spoon";
	std::string item_name = player_name + "_spoon";

	std::unique_ptr<Item> new_item = std::make_unique<ItemWeapon>(
		item_id, item_name, "A spoon found in your kitchen. At least you can do damage!",
		ItemType::WEAPON, 2, 0, 0, 1
	);

	Item* raw = new_item.get();
	_world_state.items[new_item->getUniqueID()] = std::move(new_item);
	return raw;
}


void			GasterManager::deleteEntity(Entity* entity) {
	// Get room where entity is
	std::string room = entity->getZone();
	_world_state.rooms[room]->popEntity(entity->getName());

	// Delete it from world state
	_world_state.entities.erase(entity->getID());
}


void			GasterManager::respawnPlayer(Player *player) {
	Room* old_room = getRoom(player->getZone());

	Room* spawn = getRoom("spawn");
	if (old_room)
		old_room->popPlayer(player->getName());
	if (spawn) {
		spawn->addPlayer(player);
		player->setZone(spawn->getID());
		player->setHealth(player->getMaxHealth() / 2);
		print_log("GasterManager", SuccessPlayerRespawned(player->getName()));
	}
}


// ============================================================================
// ===================      COMMANDS - ADMIN         ==========================
// ============================================================================
// * Kill a player: end his combat, send him back to the spawn. *
ReturnState		GasterManager::adminKill(const std::string& player_name) {
	Player* player = getPlayer(player_name);
	if (!player)
		return ReturnState::PLAYER_NOT_FOUND;

	// End the combat if the player is fighting
	auto combat_it = _combat_lists.find(player_name);
	if (combat_it != _combat_lists.end()) {
		combat_it->second.entity->setHealth(combat_it->second.entity->getMaxHealth());
		combat_it->second.entity->setCombat(false);	// the enemy can be fought again
		print_log("GasterManager", logCombatEnded(player_name, combat_it->second.entity->getName()));
		_combat_manager.finishCombat(player);
		_combat_lists.erase(combat_it);
	}

	respawnPlayer(player);

	print_log("GasterManager", SuccessPlayerKilledByAdmin(player_name));
	return ReturnState::VALID;
}

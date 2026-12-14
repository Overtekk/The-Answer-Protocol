/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gaster_manager.cpp                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbuchy <nbuchy@student.42lehavre.fr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/05 14:39:30 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/14 15:50:49 by nbuchy           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <memory>
# include <utility>
# include <string>
# include <unordered_map>
# include <nlohmann/json.hpp>

# include "base_class/rooms/Room.hpp"
# include "base_class/entities/Player.hpp"
# include "base_class/entities/Entity.hpp"
# include "base_class/items/Item.hpp"
# include "config/Enums.hpp"
# include "core/CombatManager.hpp"
# include "core/QuestManager.hpp"
# include "core/DialogueManager.hpp"
# include "core/CombatManager.hpp"
# include "server/manager/GasterManager.hpp"
# include "config/WorldConfig.hpp"
# include "config/WorldState.hpp"
# include "config/config_messages.h"
# include "utils/utils.h"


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


// ===========
// = PUBLIC =
// ===========
// -- Player managements --
void				GasterManager::createPlayer(const std::string& player_name) {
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


bool				GasterManager::reconnectPlayer(const std::string &player_name) {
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


bool				GasterManager::disconnectPlayer(const std::string &player_name) {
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


bool				GasterManager::deletePlayer(const std::string &player_name) {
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


bool				GasterManager::checkIfUserExist(const std::string& username) const {
	return _world_state.players.find(username) != _world_state.players.end();
}


bool				GasterManager::checkIfPlayerExist(const std::string &player_name) const {
	return _world_state.old_players.find(player_name) != _world_state.old_players.end();
}


// -- Getter --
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


const std::string	GasterManager::getRoomData(const std::string& player_name, bool add_details) const {
	// Get the zone of the player
	std::string zone_player = getPlayerRoom(player_name);
	if (zone_player.empty())
		return "";

	return _world_state.rooms.at(zone_player)->getRoomData(add_details);
}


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


const std::string	GasterManager::getPlayerStatus(const std::string &player_name, bool details) const {
	const Player* player = getPlayer(player_name);
	if (!player)
		return "";

	std::string result = "\"HP\": " + std::to_string(player->getHealth()) + "/" + std::to_string(player->getMaxHealth());
	result += "\"Defense\": " +std::to_string(player->getDefense());

	if (details)
		result += "\"Magic\": " +std::to_string(player->getMagicValue());

	return result;
}


const std::string	GasterManager::useItem(const std::string &player_name, const std::string &item_name) {
	Player* player = getPlayer(player_name);
	if (!player)
		return "";
    std::optional<ItemID> item_id = player->getItemIdByName(item_name);
    if (item_id == std::nullopt) {
        // Not in the inventory: does this item exist in the game at all?
        if (_world_data.items.find(item_name) == _world_data.items.end()) {
            print_log_warn("GasterManager", errCantFindItem(item_name));
            return ITEM_NO;
        }
        print_log_warn("GasterManager", errItemNotInInventory(player_name, item_name));
        return ITEM_NO_INVENTORY;
    }

    Item* item = player->getItem(*item_id);


	if (!player->checkItemInInventory(item->getUniqueID())) {
		print_log_warn("GasterManager", errItemNotInInventory(player_name, item_name));
		return ITEM_NO_INVENTORY;
	}

	std::string result_message = "";

	if (item->getType() == ItemType::WEAPON)
		result_message = logPlayerUseWeapon(item_name);

	else if (item->getType() == ItemType::KEY)
		result_message = logPlayerUseKey(item_name);


	else {
		int hp_gained = item->getHP();
		player->setHealth(std::clamp(player->getHealth() + hp_gained, 0, player->getMaxHealth()));
		print_log("GasterManager", logCombatItemUsed(player_name, item_name, hp_gained));
		result_message = logPlayerUseConsumable(item_name, hp_gained);
		player->removeItemFromInventory(item->getUniqueID());
	}

	return result_message;
}


// ===========
// = PRIVATE =
// ===========
// -- Getter --
const Player*		GasterManager::getPlayer(const std::string& player_name) const {
	auto it = _world_state.players.find(player_name);
	if (it == _world_state.players.end()) {
		print_log_error("GasterManager", errCantFindPlayer(player_name));
		return nullptr;
	}
	return it->second.get();
}


// * Get a player. *
Player* 			GasterManager::getPlayer(const std::string& player_name) {
    return const_cast<Player*>(std::as_const(*this).getPlayer(player_name));
}


// * Get a room (const). *
const Room*			GasterManager::getRoom(const std::string& room_id) const {
	auto it = _world_state.rooms.find(room_id);
	if (it == _world_state.rooms.end()) {
		print_log_error("GasterManager", errCantFindRoom(room_id));
		return nullptr;
	}
	return it->second.get();
}


// * Get a room. *
Room*				GasterManager::getRoom(const std::string& room_id) {
	return const_cast<Room*>(std::as_const(*this).getRoom(room_id));
}


// * Get an entity (const). *
const Entity*		GasterManager::getEntity(const std::string& entity_id) const {
	auto it = _world_state.entities.find(entity_id);
	if (it == _world_state.entities.end()) {
		print_log_warn("GasterManager", errCantFindEntity(entity_id));
		return nullptr;
	}
	return it->second.get();
}


// * Get an entity. *
Entity*				GasterManager::getEntity(const std::string& entity_id) {
	return const_cast<Entity*>(std::as_const(*this).getEntity(entity_id));
}


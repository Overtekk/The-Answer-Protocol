/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gaster_actions.cpp                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 11:15:47 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/10 11:20:09 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <memory>
# include <string>
# include <unordered_map>

# include "base_class/rooms/Room.hpp"
# include "base_class/entities/Player.hpp"
# include "base_class/entities/NPCShop.hpp"
# include "base_class/items/Item.hpp"
# include "core/QuestManager.hpp"
# include "server/manager/GasterManager.hpp"
# include "config/WorldConfig.hpp"
# include "config/WorldState.hpp"
# include "config/Enums.hpp"
# include "config/config_messages.h"
# include "utils/utils.h"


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


const std::string	GasterManager::getPlayerInventory(const std::string& player_name, bool add_details) const {
	const Player* player = getPlayer(player_name);
	if (!player)
		return "Player not found";

	return player->getItemInInventory(add_details);
}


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


const std::string	GasterManager::getPlayerMoneyForGUI(const std::string &player_name) const {
	const Player* player = getPlayer(player_name);
	if (!player)
		return "";

	return std::to_string(player->getMoney());
}


ReturnState			GasterManager::adminKill(const std::string& player_name) {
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

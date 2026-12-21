/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gaster_world.cpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 10:59:45 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/21 15:59:40 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <algorithm>
# include <memory>
# include <stdexcept>
# include <utility>
# include <string>
# include <unordered_map>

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
# include "core/QuestManager.hpp"
# include "server/manager/GasterManager.hpp"
# include "config/WorldConfig.hpp"
# include "config/WorldState.hpp"
# include "config/Enums.hpp"
# include "config/config_messages.h"
# include "utils/utils.h"


// ===========
// = PRIVATE =
// ===========
void					GasterManager::createRoom() {
	for (const auto& [loc_id, loc] : _world_data.locations) {
		auto new_room = std::make_unique<Room>(
			loc_id, loc.name, loc.description, loc.tile_map, loc.special
		);
		_world_state.rooms[loc_id] = std::move(new_room);
	}
}


void					GasterManager::createEntities() {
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


void					GasterManager::fillRoomsData() {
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


void					GasterManager::fillShopNPC(Entity* entity) {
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


Item*					GasterManager::createItem(const std::string& item_id) {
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


Item*					GasterManager::createStartingWeapon(std::string& player_name) {
	// the commands lowercase their argument, so the id must be lowercase too
	std::string item_id = player_name + "_spoon";
	lower_the_string(item_id);
	std::string item_name = player_name + "_spoon";

	std::unique_ptr<Item> new_item = std::make_unique<ItemWeapon>(
		item_id, item_name, "A spoon found in your kitchen. At least you can do damage!",
		ItemType::WEAPON, 8, 0, 0, 1
	);

	Item* raw = new_item.get();
	_world_state.items[new_item->getUniqueID()] = std::move(new_item);
	return raw;
}


void					GasterManager::deleteEntity(Entity* entity) {
	// Remove it from every room where it is (the same entity can be in several rooms)
	for (const auto& [room_id, config] : _world_data.locations) {
		if (std::find(config.spawns.begin(), config.spawns.end(), entity->getID()) != config.spawns.end())
			_world_state.rooms[room_id]->popEntity(entity->getName());
	}

	// Delete it from world state
	_world_state.entities.erase(entity->getID());
}


void					GasterManager::respawnPlayer(Player *player) {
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

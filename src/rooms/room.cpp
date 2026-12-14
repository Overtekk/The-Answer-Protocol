/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   room.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/01 11:59:13 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/10 10:35:36 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <filesystem>
# include <unordered_map>
# include <vector>
# include <string>

# include <nlohmann/json.hpp>
# include "base_class/rooms/Room.hpp"
# include "config/Enums.hpp"
# include "config/config_messages.h"
# include "utils/utils.h"


namespace fs = std::filesystem;


// ============================================================================
// =========================       UTILS      =================================
// ============================================================================
// * Return the text as a quoted JSON string, with the special characters escaped. *
static std::string	to_json_string(const std::string& text) {
	return nlohmann::json(text).dump();
}

// * Format a list of strings as ["a", "b"]. *
static std::string	format_list(const std::vector<std::string>& list) {
	std::string	out = "[";
	for (size_t i = 0; i < list.size(); i++) {
		if (i > 0)
			out += ", ";
		out += to_json_string(list[i]);
	}
	return out + "]";
}

// * Format a list of already formatted elements as [a, b] (no quotes added). *
static std::string	format_raw_list(const std::vector<std::string>& list) {
	std::string	out = "[";
	for (size_t i = 0; i < list.size(); i++) {
		if (i > 0)
			out += ", ";
		out += list[i];
	}
	return out + "]";
}

// ============================================================================
// =========================      METHODS      ================================
// ============================================================================
Room::Room(
	const std::string& id, const std::string& name, const std::string& description,
	const fs::path& background, const bool special
):
	_id(id),
	_name(name),
	_description(description),
	_background(background),
	_special(special)
	{
		this->_exits[Direction::NORTH] = nullptr;
		this->_exits[Direction::SOUTH] = nullptr;
		this->_exits[Direction::EAST] = nullptr;
		this->_exits[Direction::WEST] = nullptr;
	}

// ============================================================================
// =========================        DATA      =================================
// ============================================================================

// Get the data of a room with a json structure dumped. *
std::string	Room::getRoomData(bool add_details) {
	// Exits
	std::string	exits;
	for (Direction dir : {Direction::NORTH, Direction::SOUTH, Direction::EAST, Direction::WEST}) {
		Room* room = this->getFromDirection(dir);
		if (room == nullptr)
			continue;
		if (!exits.empty())
			exits += ", ";
		exits += to_json_string(direction_to_string(dir)) + ": " + to_json_string(room->getID());
	}
	// List of players
	std::vector<std::string>	list_players;
	for (const auto& it : _players) {
		list_players.push_back(it.second->getName());
	}
	// List of items
	std::vector<std::string>	list_items;
	for (const auto& it : _items) {
		if (add_details)
			list_items.push_back(format_list({it.second->getID(), item_type_to_string(it.second->getType())}));
		else
			list_items.push_back(to_json_string(it.second->getID()));
	}
	// List of entities
	std::vector<std::string>	list_npcs;
	for (const auto& it : _entity) {
		if (add_details)
			list_npcs.push_back(format_list({it.second->getID(), enemy_type_to_string(it.second->getType())}));
		else
			list_npcs.push_back(to_json_string(it.second->getID()));
	}

	return "{ \"room\": { \"id\": " + to_json_string(this->getID())
		+ ", \"name\": " + to_json_string(this->getName())
		+ ", \"description\": " + to_json_string(this->getDescription())
		+ ", \"exits\": {" + exits + "} }"
		+ ", \"players\": " + format_list(list_players)
		+ ", \"items\": " + format_raw_list(list_items)
		+ ", \"npcs\": " + format_raw_list(list_npcs) + " }";
}

// ============================================================================
// ===========================       ID      ==================================
// ============================================================================

const std::string&	Room::getID() const { return _id; }


// ============================================================================
// ===========================      NAME      =================================
// ============================================================================

std::string	Room::getName() const {
	return (this->_name);
}

bool	Room::setName(const std::string& new_name) {
	if (new_name.length() >= 3 && new_name.length() <= 20) {
		this->_name = new_name;
		return (true);
	}
	sendObjectError("Can't modify name. Minimum 3 and maximum 20 characters.");
	return (false);
}

// ============================================================================
// ===========================      DESC      =================================
// ============================================================================

std::string	Room::getDescription() const {
	return (this->_description);
}

bool	Room::setDescription(const std::string& new_desc) {
	if (new_desc.length() >= 5 && new_desc.length() <= 50)
	{
		this->_description = new_desc;
		return (true);
	}
	sendObjectError("Can't modify desc. Minimum 3 and maximum 20 characters.");
	return (false);
}

// ============================================================================
// ===========================      TEXTURE      ==============================
// ============================================================================

fs::path	Room::getBGTexturePath() const {
	return (this->_background);
}

// ============================================================================
// ===========================      PLAYER      ===============================
// ============================================================================

bool	Room::addPlayer(Player* player) {
	if (player == nullptr) {
		this->sendObjectError("Player's pointer point to null");
		return (false);
	}

	const std::string name = player->getName();
	if (this->_players.count(name) == 1) {
		this->sendObjectError("Player already in room");
		return (false);
	}
	this->_players[name] = player;
	return (true);
}

Player*	Room::popPlayer(const std::string& name) {
	if (this->_players.count(name) == 1)
	{
		Player  *player = this->_players[name];
		this->_players.erase(name);
		return (player);
	}
	this->sendObjectError("Invalide player name key (Player not in room)");
	return (nullptr);
}

Player*	Room::getPlayer(const std::string& name) {
	if (this->_players.count(name) == 1) {
		return (this->_players[name]);
	}
	this->sendObjectError("Invalide player name key (Player not in room)");
	return (nullptr);
}

// ============================================================================
// ===========================   Entity   =====================================
// ============================================================================

bool	Room::addEntity(Entity* entity) {
	if (entity == nullptr)
	{
		this->sendObjectError("entity's pointer point to null");
		return (false);
	}

	const std::string name = entity->getName();
	if (this->_entity.count(name) == 1)
	{
		this->sendObjectError("entity already in room");
		return (false);
	}
	this->_entity[name] = entity;
	return (true);
}

Entity	*	Room::popEntity(const std::string& name) {
	if (this->_entity.count(name) == 1)
	{
		Entity  *entity = this->_entity[name];
		this->_entity.erase(name);
		return (entity);
	}
	this->sendObjectError("Invalide entity name key (entity not in room)");
	return (nullptr);
}

Entity*	Room::getEntity(const std::string& name) {
	if (this->_entity.count(name) == 1)
		return (this->_entity[name]);
	this->sendObjectError("Invalide entity name key (entity not in room)");
	return (nullptr);
}

// ============================================================================
// ============================      ITEMS      ===============================
// ============================================================================

bool	Room::placeItem(Item* item) {
	if (item == nullptr)
	{
		this->sendObjectError("Item's pointer point to null");
		return (false);
	}
	ItemID  item_id = item->getUniqueID();
	if (this->_items.count(item_id) == 1)
	{
		this->sendObjectError("Exact item already in room");
		return (false);
	}
	this->_items[item_id] = item;
	return (true);
}

Item*	Room::popItem(ItemID item_id) {
	if (this->_items.count(item_id) == 1)
	{
		Item*   item = this->_items[item_id];
		this->_items.erase(item_id);
		return (item);
	}
	this->sendObjectError("Invalide item name key (item not in room)");
	return (nullptr);
}

Item*	Room::getItem(ItemID item_id) {
	if (this->_items.count(item_id) == 1)
		return (this->_items[item_id]);
	this->sendObjectError("Invalide item name key (item not in room)");
	return (nullptr);
}

Item*	Room::findItemByName(const std::string &item_id) {
	for (const auto& [id, item] : _items) {
		if (item && item->getID() == item_id)
			return item;
	}
	return nullptr;
}

// ============================================================================
// ============================      ITEMS      ===============================
// ============================================================================

void	Room::setExitNorth(Room* room) {
	this->_exits[Direction::NORTH] = room;
}

void	Room::setExitSouth(Room* room) {
	this->_exits[Direction::SOUTH] = room;
}

void	Room::setExitEast(Room* room) {
	this->_exits[Direction::EAST] = room;
}

void	Room::setExitWest(Room* room) {
	this->_exits[Direction::WEST] = room;
}

void	Room::setExitUnknown(Room* room) {
	this->_exits[Direction::UNKNOWN] = room;
}

Room*	Room::getFromDirection(Direction direction) {
	return (this->_exits[direction]);
}

// ============================================================================
// =======================      Special stats      ============================
// ============================================================================
bool	Room::isSpecial() const {
	return (this->_special);
}

// ============================================================================
// =======================        ERRORS      =================================
// ============================================================================
void	Room::sendObjectError(const std::string& error) const {
	 print_log_error("Room", errObject(error));
}

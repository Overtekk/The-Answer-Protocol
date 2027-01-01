/* *********************************************************************** */
/*                                                                         */
/*                                                     :::      ::::::::   */
/* Player.cpp                                        :+:      :+:    :+:   */
/*                                                 +:+ +:+         +:+     */
/* By: roandrie <roandrie@student.42lehavre.fr   +#+  +:+       +#+        */
/*                                             +#+#+#+#+#+   +#+           */
/* Created: 2026/09/21 14:06:43 by roandrie        #+#    #+#              */
/* Updated: 2026/12/29 13:52:26 by roandrie        ###   ########.fr       */
/*                                                                         */
/* *********************************************************************** */

# include <algorithm>
# include <string>
# include <utility>
# include <chrono>
# include <map>
# include <optional>
# include <unordered_map>
# include <vector>

# include "base_class/entities/Player.hpp"
# include "base_class/items/Item.hpp"
# include "config/Enums.hpp"
# include "config/Groups.hpp"
# include "utils/utils.h"


// ============================================================================
// =====================       CONSTRUCTOR      ===============================
// ============================================================================
Player::Player(const std::string& name):
	Entity(std::to_string(_id++), name, "", EnemyType::UNKNOWN, 100)
	{}


// ============================================================================
// ====================       PUBLIC METHODS      =============================
// ============================================================================


// ============================================================================
// ====================          GETTER      ==================================
// ============================================================================
std::vector<std::string>	Player::getCurrentQuests() const {
	std::vector<std::string>	quests_list;

	for (const auto& quest_id : _quests) {
		if (quest_id.second == QuestState::IN_PROGRESS)
			quests_list.push_back(quest_id.first);
	}
	return quests_list;
}


std::vector<std::string>	Player::getCompletedQuests() const {
	std::vector<std::string>	quests_list;

	for (const auto& quest_id : _quests) {
		if (quest_id.second == QuestState::COMPLETED)
			quests_list.push_back(quest_id.first);
	}
	return quests_list;
}


QuestState	Player::getQuestStatut(const std::string& quest_id) const {
	const auto it = _quests.find(quest_id);
	if (it == _quests.end())
		return QuestState::NOT_FOUND;
	return it->second;
}


int	Player::getDefense() const { return _defense; }


int	Player::getLuck() const { return _luck; }


int	Player::getMoney() const { return _money; }


int	Player::getMagicValue() const { return _magic; }


bool	Player::hasMinigamePause() const { return _minigame_pause; }


const std::string	Player::getCurrentShop() const { return _current_shop_id; }


Groups*			Player::getGroup() { return _group; }


const Groups*	Player::getGroup() const { return _group; }


// ============================================================================
// ====================          SETTER      ==================================
// ============================================================================
// * Add a quest to the player. *
void	Player::addQuest(const std::string& quest_id) { _quests[quest_id] = QuestState::IN_PROGRESS; }


// * Remove a quest from the player. *
void	Player::removeQuest(const std::string& quest_id) { _quests.erase(quest_id); }


// * Set a quest as completed. *
void	Player::setQuestCompleted(const std::string& quest_id) { _quests[quest_id] = QuestState::COMPLETED; }


// * Set the new defense value. *
void	Player::setDefense(int new_value) { _defense = std::max(0, new_value); }


// * Set the new luck value. *
void	Player::setLuck(int new_value) { _luck = std::max(0, new_value); }


void	Player::setMoney(int new_value) { _money = std::max(0, new_value); }


void	Player::setMagic(int new_value) { _magic = std::max(0, new_value); }


void	Player::setCurrentShop(const std::string &entity_id) { _current_shop_id = entity_id; }


void	Player::setMinigamePause(bool new_state) { _minigame_pause = new_state; }


// ============================================================================
// ====================      INVENTORY SYSTEM      ============================
// ============================================================================
// * Add an item to the player inventory. *
Item* Player::addItemToInventory(Item* item) {
	if (!item) {
		sendObjectError("Can't add item: null pointer provided.");
		return nullptr;
	}

	ItemID id = item->getUniqueID();
	_inventory[id] = item;
	return item;
}


// * Pop item from inventory. *
Item* Player::popItemFromInventory(ItemID id) {
	auto it = _inventory.find(id);
	if (it != _inventory.end()) {
		Item* item = it->second;
		_inventory.erase(it);
		return item;
	}
	sendObjectError("Can't pop item: ID " + std::to_string(id) + " not in player inventory.");
	return nullptr;
}


// * Remove an item from the player inventory. *
bool Player::removeItemFromInventory(ItemID id) {
	return _inventory.erase(id) > 0;
}


// * Check for an item in the player inventory. *
bool Player::checkItemInInventory(ItemID id) const {
	return _inventory.find(id) != _inventory.end();
}


// * Get the item by ID from the player inventory. *
const Item* Player::getItem(ItemID id) const {
	auto it = _inventory.find(id);
	if (it != _inventory.end()) {
		return it->second;
	}
	return nullptr;
}


// * Get the item by ID from the player inventory. *
Item* Player::getItem(ItemID id) {
	return const_cast<Item*>(std::as_const(*this).getItem(id));
}


// * Get the ID of an item by its name. *
std::optional<ItemID> Player::getItemIdByName(const std::string& name) const {
	for (const auto& [id, item] : _inventory) {
		if (item && item->getID() == name) {
			return id;
		}
	}
	return std::nullopt;
}


// * Get the inventory of the player. *
std::string Player::getItemInInventory(bool add_details) const {
	if (_inventory.empty() && _equipped_weapon == nullptr) {
		return "No item in inventory. | " + std::to_string(getMoney()) + "$";
	}

	std::string inventory = "Item in " + this->getName() + "'s inventory: [";
	if (this->getEquippedWeapon() != nullptr)
		inventory += "{\"Equipped\": \"" + _equipped_weapon->getID() + "\"}, ";

	for (const auto& [id, item] : _inventory) {
		if (item) {
			if (add_details)
				inventory += "[";

			inventory += "\"" + item->getID();
			inventory += "\", ";

			if (add_details) {
				inventory += "\"" + item_type_to_string(item->getType());
				inventory += "\"], ";
			}
		}
	}

	inventory.pop_back();
	inventory.pop_back();
	inventory += "] | " + std::to_string(getMoney()) + "$";

	return inventory;
}


std::string	Player::getConsumableInInventory() const {
	if (_inventory.empty())
		return "No available item";

	std::string inventory = "";
	for (const auto& [id, item] : _inventory) {
		if (item) {
			if (item->getType() == ItemType::CONSUMABLE)
				inventory += "[\"" + item->getName() + "\", restore " + std::to_string(item->getHP()) + " HP], ";
		}
	}

	inventory.pop_back();
	inventory.pop_back();
	return inventory;
}


Item*	Player::getEquippedWeapon() const { return _equipped_weapon; }


void	Player::setEquippedWeapon(Item* new_weapon) {
	_equipped_weapon = new_weapon;
	Entity::setAttackValue(new_weapon ? new_weapon->getDamage() : 1);
}


int		Player::getInventorySize() { return _inventory.size(); }


// ============================================================================
// ====================       DIALOGUE SYSTEM      ============================
// ============================================================================
// * Set a new index for the given entity. *
void	Player::setDialogueIndex(const std::string& entity_id, int new_index) {
	_dialogue_state[entity_id] = new_index;
}


// * Get the current index of an entity. *
int 	Player::getDialogueIndex(const std::string& entity_id) const {
	const auto& it = _dialogue_state.find(entity_id);
	if (it == _dialogue_state.end())
		return 0;

	return it->second;
}


// ============================================================================
// ====================       GROUP SYSTEM      ===============================
// ============================================================================
bool	Player::isInGroup() const { return _group != nullptr; }


void	Player::addToGroup(Groups* group) {
	group->members.push_back(this);
	_group = group;
}


void	Player::removeFromGroup(Groups* group) {
	// remove this player from the members
	auto it = std::remove(group->members.begin(), group->members.end(), this);
	group->members.erase(it, group->members.end());

	// if the leader leaves and someone remains, the first remaining member becomes leader
	if (group->leader == this && !group->members.empty())
		group->leader = group->members.front();

	_group = nullptr;
}


void	Player::inviteToGroup(Groups* group) {
	group->invitation.push_back(this);
	_pending_invite = group;
	_has_pending_invite = true;
	_invite_expiry = std::chrono::steady_clock::now() + std::chrono::minutes(TIME_IN_MIN_BEFORE_GROUP_INVITE_EXPIRE);
}


bool	Player::hasGroupInvitation() const { return _has_pending_invite && std::chrono::steady_clock::now() < _invite_expiry; }


Groups*	Player::getInvitedGroup() { return _pending_invite; }


void	Player::clearGroupInvitation() {
	if (!_pending_invite)
		return;

	_has_pending_invite = false;

	auto it = std::remove(_pending_invite->invitation.begin(), _pending_invite->invitation.end(), this);
	_pending_invite->invitation.erase(it, _pending_invite->invitation.end());

	_pending_invite = nullptr;
}

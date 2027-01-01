/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Player.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/17 16:05:44 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/29 14:05:05 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

# include <string>
# include <map>
# include <optional>
# include <unordered_map>
# include <vector>
# include <chrono>

# include "Entity.hpp"
# include "base_class/items/Item.hpp"
# include "config/Enums.hpp"
# include "config/Groups.hpp"
# include "config/config.hpp"


# define TIME_IN_MIN_BEFORE_GROUP_INVITE_EXPIRE	2


// PlayerID for the session
using PlayerID = uint64_t;


// * Represent a player *
class Player : public Entity {
	private :
		std::map<ItemID, Item*>						_inventory;
		std::unordered_map<std::string, QuestState>	_quests;
		Item*										_equipped_weapon = nullptr;

		// Information
		std::unordered_map<std::string, int>	_dialogue_state;
		std::string								_current_shop_id;
		Groups*									_group = nullptr;
		Groups*									_pending_invite = nullptr;
		bool									_has_pending_invite = false;
		bool									_minigame_pause = MINIGAME_PAUSE_BY_DEFAULT;
		std::chrono::steady_clock::time_point	_invite_expiry;

		// Stats
		int	_defense = 5;
		int	_luck = 10;
		int	_money = 20;
		int _magic = 0;

		inline static	PlayerID _id = 1;

	public :
		// --- CONSTRUCTOR ---
		Player(const std::string& name);
		// --- DESTRUCTOR ---
        ~Player() override = default;

		// --- GETTER ---
		std::vector<std::string>	getCurrentQuests() const;
		std::vector<std::string>	getCompletedQuests() const;
		QuestState					getQuestStatut(const std::string& quest_id) const;
		int							getDefense() const;
		int							getLuck() const;
		int							getMoney() const;
		const std::string			getCurrentShop() const;
		int							getMagicValue() const;
		bool						hasMinigamePause() const;
		Groups*						getGroup();
		const Groups*				getGroup() const;

		// --- SETTER ---
		void	addQuest(const std::string& quest_id);
		void	removeQuest(const std::string& quest_id);
		void	setQuestCompleted(const std::string& quest_id);
		void	setDefense(int new_value);
		void	setLuck(int new_value);
		void	setMoney(int new_value);
		void	setMagic(int new_value);
		void	setCurrentShop(const std::string& entity_id);
		void	setMinigamePause(bool new_state);

		// --- INVENTORY SYSTEM ---
		Item* 					addItemToInventory(Item* item);
		Item* 					popItemFromInventory(ItemID id);
		bool					removeItemFromInventory(ItemID id);
		const Item*				getItem(ItemID id) const;
		Item* 					getItem(ItemID id);
		std::optional<ItemID>	getItemIdByName(const std::string& name) const;
		int						getInventorySize();
		bool 					checkItemInInventory(ItemID id) const;
		std::string				getItemInInventory(bool add_details) const;
		std::string				getConsumableInInventory() const;

		Item*			getEquippedWeapon() const;
		void			setEquippedWeapon(Item* new_weapon);

		// --- DIALOGUE SYSTEM ---
		void	setDialogueIndex(const std::string& entity_id, int new_index);
		int		getDialogueIndex(const std::string& entity_id) const;

		// --- GROUP SYSTEM ---
		bool	isInGroup() const;
		void	addToGroup(Groups* group);
		void	removeFromGroup(Groups* group);
		void	inviteToGroup(Groups* group);

		bool	hasGroupInvitation() const;
		Groups*	getInvitedGroup();
		void	clearGroupInvitation();
};

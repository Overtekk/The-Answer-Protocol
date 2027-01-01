/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   GasterManager.hpp                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/05 14:52:27 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/29 14:34:00 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

# include <chrono>
# include <queue>
# include <string>
# include <tuple>
# include <unordered_map>
# include <vector>

# include "base_class/entities/Entity.hpp"
# include "config/Enums.hpp"
# include "config/WorldConfig.hpp"
# include "config/WorldState.hpp"
# include "core/CombatTypes.hpp"
# include "core/QuestManager.hpp"
# include "core/DialogueManager.hpp"
# include "core/ShopManager.hpp"
# include "core/CombatManager.hpp"
# include "server/TCPEnumsType.hpp"


// Dialogue
enum class TalkStatus {OK, NOT_FOUND, NO_DIALOGUE, OPEN_SHOP};
struct TalkResult {
	TalkStatus	status = TalkStatus::NOT_FOUND;
	std::string	entity_name;
	std::string entity_id;
	std::string	text;
	bool		has_more = false;
};

// Combat logic
enum class CombatTurn {PLAYER, ENTITY, NONE};
inline constexpr std::chrono::milliseconds	COMBAT_CLOCK_DELAY{600};

// A message to send to a player (the server writes it in the session of the player).
struct CombatMessage {
	std::string	player_name;
	std::string	text;
	bool		combat_over = false;
	bool		silent = false;
};

// Progress of a combat between player and enemy
struct CombatProgress {
	Player*			player;
	Entity*			entity;
	CombatTurn		turn = CombatTurn::PLAYER;
	// context and status
	CombatContext							context;
	std::chrono::steady_clock::time_point	next_action_time;
	std::queue<std::string>					messages;			// messages waiting to be sent, one per delay
	CombatStatus							end_status = CombatStatus::NOTHING;	// result of the enemy action
	// input waiting
	bool									waiting_input = false;
	std::chrono::milliseconds				input_time_limit{0};
	std::chrono::steady_clock::time_point	deadline;
	// the mini game waits for the player to press [ENTER]
	bool									waiting_ready = false;
	std::chrono::steady_clock::time_point	pause_start;
};


enum class GroupReturn { IN_GROUP, NOT_LEADER, NOT_IN_GROUP, PLAYER_NO_EXIST, PLAYER_INVITED_IN_A_GROUP, ALREADY_INVITED, NO_INVITATION, GROUP_NAME_TAKEN, SUCCESS};

// Group
struct GroupResultReturn {
	GroupReturn					result;
	std::string					success_msg;
	std::string					group_name;
	std::vector<std::string>	members_list;
};


// * Orchestor of the program. *
class GasterManager {
	private :
		WorldConfig	_world_data;
		WorldState	_world_state;

		QuestManager	_quest_manager;
		DialogueManager	_dialogue_manager;
		CombatManager	_combat_manager;
		ShopManager		_shop_manager;

		std::unordered_map<std::string, CombatProgress>	_combat_lists;

		// == WORLD ==
		void					createRoom();
		void					createEntities();
		void					fillRoomsData();
		void					fillShopNPC(Entity* entity);
		std::unique_ptr<Item>	buildItem(const std::string& item_id, const ItemConfig& item);
		Item*					createItem(const std::string& item_id);
		Item*					createStartingWeapon(std::string& player_name);
		void					deleteEntity(Entity* entity);
		void					respawnPlayer(Player* player);

		// == GETTER ==
		const Player*	getPlayer(const std::string& player_name) const;
		Player*			getPlayer(const std::string& player_name);
		const Room*		getRoom(const std::string& room_id) const;
		Room*			getRoom(const std::string& room_id);
		const Entity*	getEntity(const std::string& entity_id) const;
		Entity*			getEntity(const std::string& entity_id);

		// == DIALOGUES HELPER ==
		bool	isConditionMet(const Player& player, const DialogueStage& stage) const;
		int		getTalkLimit(const Player& player, const std::vector<DialogueStage>& stages) const;

		// == COMBAT HELPER ==
		void	closeEnemyTurn(CombatProgress& combat);
		bool	finishMinigame(std::vector<CombatMessage>& result, CombatProgress& combat, const std::string& player_name);
		void	animation_combat_logic(std::vector<CombatMessage>& result, CombatProgress& combat, const std::string& player_name,std::chrono::steady_clock::time_point now);
		bool	simulate_enemy_turn(CombatProgress& combat, std::chrono::steady_clock::time_point now);

		// === GROUP HELPER ==
		void	removePlayerFromGroup(Player* player);

	public :
		// --- CONSTRUCTOR ---
		GasterManager(WorldConfig& world_data);
		// --- DESTRUCTOR ---
		~GasterManager() = default;

		// --- GETTER ---
		const std::string	getListOfPlayers() const;
		const std::string	getRoomData(const std::string& player_name, bool add_details) const;
		const std::string	getPlayerRoom(const std::string& player_name) const;

		// --- CREATE PLAYER ---
		void	createPlayer(const std::string& player_name);
		bool	reconnectPlayer(const std::string& player_name);
		// --- DISCONNECTING ---
		bool	disconnectPlayer(const std::string& player_name);
		bool	deletePlayer(const std::string& player_name);

		// --- MOVEMENT ---
		ReturnState	movePlayer(const std::string& player_name, const Direction direction);

		// --- ITEMS MANAGEMENT ---
		const std::string	getPlayerInventory(const std::string& player_name, bool add_details) const;
		ReturnState			takeItem(const std::string& player_name, const std::string& item_name);
		ReturnState			dropItem(const std::string& player_name, const std::string& item_name);
		ReturnState			equipNewWeapon(const std::string& player_name, const std::string& item_name);
		const std::string	getItemStat(const std::string& player_name, const std::string& item_name, bool in_shop);
		const std::string	getPlayerStatus(const std::string& player_name, bool details) const;
		const std::string	useItem(const std::string& player_name, const std::string& item_name);

		// --- DIALOGUE MANAGEMENT ---
		TalkResult			getDialogue(const std::string& player_name, const std::string& entity_id);

		// --- SHOP MANAGEMENT ---
		const std::string	enterShop(const std::string& player_name, const std::string& entity_id);
		const std::string	getShopItemsList(const std::string& player_name) const;
		ReturnState			buyItem(const std::string& player_name, const std::string& item_id);
		const std::string	leaveShop(const std::string& player_name);
		const std::string	getBuyOKmessage(const std::string& player_name) const;
		const std::string	getBuyNOmessage(const std::string& player_name) const;
		const std::string	getPlayerMoney(const std::string& player_name) const;

		// --- COMBAT MANAGEMENT ---
		std::vector<CombatMessage>	updateCombats();

		ReturnState					isEnemyType(const std::string& player_name, const std::string& entity_id);
		const std::string			initCombat(const std::string& player_name);
		const std::string			getCombatStatus(const std::string& player_name);
		const std::string			getConsumableItemsList(const std::string& player_name);
		const std::string			useConsumableItem(const std::string& player_name, const std::string& item_name);
		const std::string			combatPlayerAttack(const std::string& player_name);
		const std::string			combatEnemyAttack(const std::string& player_name);
		CombatStatus				checkCombatStatus(const std::string& player_name, std::string& rewards_msg);
		CombatStatus				checkCombatStatus(const std::string& player_name, std::string& rewards_msg, std::string& killed_msg);
		bool						canFlee(const std::string& player_name);
		bool						tryFlee(const std::string& player_name);
		bool						trySpare(const std::string& player_name, std::string& rewards_msg);
		void						finishCombat(const std::string& player_name);
		ActReturn					combatAct(const std::string &player_name, const std::string& action);
		bool						isWaitingInput(const std::string& player_name) const;
		bool						isInMinigame(const std::string& player_name) const;
		void						addMinigamePress(const std::string& player_name);
		bool						pauseActMinigame(const std::string& player_name);
		bool						startMinigame(const std::string& player_name);
		bool						setMinigamePause(const std::string& player_name, bool new_state);
		void						addMinigameMove(const std::string& player_name, Direction direction);
		std::vector<std::string>	combatEnemyInput(const std::string& player_name, const std::string& input);
		CombatTurn					getCombatWhoTurn(const std::string& player_name);
		const std::string			changeCombatWhoTurn(const std::string& player_name, CombatTurn turn, std::chrono::milliseconds extra_delay = std::chrono::milliseconds(0));

		// --- QUESTS ---
		const std::string	getPlayerQuests(const std::string& player_name) const;
		const std::string	getQuestDescription(const std::string& player_name, const std::string& quest_id) const;

		// --- CHAT ---
		std::tuple<std::string, std::vector<std::string>>	sendChatMessage(const std::string& player_name, const std::string& message, ChatScope scope);

		// --- GROUPS ---
		GroupResultReturn	createGroup(const std::string& player_name, const std::string& group_name);
		GroupResultReturn	inviteToGroup(const std::string& player_name, const std::string& player_invited);
		GroupResultReturn	joinGroup(const std::string& player_name);
		GroupResultReturn	leaveGroup(const std::string& player_name);
		GroupResultReturn	infoGroup(const std::string& player_name);
		std::vector<std::string>	getGroupMates(const std::string& player_name);

		// --- CHECKER ---
		bool	checkIfUserExist(const std::string& username) const;
		bool	checkIfPlayerExist(const std::string& player_name) const;

		// --- GUI ---
		const std::string	getPlayerMoneyForGUI(const std::string& player_name) const;

		// --- ADMIN ---
		ReturnState	adminKill(const std::string& player_name);
		ReturnState	adminGive(const std::string& player_name, const std::string& item_id, int quantity);
};

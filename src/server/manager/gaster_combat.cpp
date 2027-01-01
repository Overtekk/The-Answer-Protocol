/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gaster_combat.cpp                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 11:04:28 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/29 14:02:06 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <chrono>
# include <optional>
# include <utility>
# include <string>
# include <unordered_map>
# include <vector>
# include <nlohmann/json.hpp>

# include "base_class/rooms/Room.hpp"
# include "base_class/entities/Player.hpp"
# include "base_class/entities/Entity.hpp"
# include "base_class/entities/Enemy.hpp"
# include "base_class/items/Item.hpp"
# include "core/CombatManager.hpp"
# include "core/CombatTypes.hpp"
# include "core/QuestManager.hpp"
# include "core/DialogueManager.hpp"
# include "core/CombatManager.hpp"
# include "server/manager/GasterManager.hpp"
# include "config/Enums.hpp"
# include "config/config_messages.h"
# include "utils/utils.h"


# define MIN_PRESS_DELAY_IN_MS	50
# define FRAME_TIME_IN_MS	200
# define NUMBER_TIME_IN_MS	500


// ==========
// = HELPER =
// ==========
static void	logCombatEnemyDamage(int old_player_hp, Player* player, Entity* entity) {
	int enemy_damage = old_player_hp - player->getHealth();
	if (enemy_damage > 0)
		print_log("GasterManager", logCombatEnemyHit(entity->getName(), player->getName(), enemy_damage, player->getHealth(), player->getMaxHealth()));
	else
		print_log("GasterManager", logCombatEnemyMissed(entity->getName(), player->getName()));
}


// ==========
// = PUBLIC =
// ==========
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
	const std::chrono::time_point now = std::chrono::steady_clock::now();

	// find the combat with the player name
	for (const std::string& name : player_names) {
		auto it = _combat_lists.find(name);
		if (it == _combat_lists.end())
			continue;

		// get the combat stats
		CombatProgress& combat = it->second;

		// the mini game waits for [ENTER]
		if (combat.waiting_ready)
			continue;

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
			if (finishMinigame(result, combat, name))
				finishCombat(name);

			continue;
		}

		// rolling numbers during the player mini game
		else if (combat.turn == CombatTurn::PLAYER && combat.context.minigame_deadline && combat.context.next_number && now >= *combat.context.next_number) {
			combat.context.next_number = now + std::chrono::milliseconds(NUMBER_TIME_IN_MS);

			CombatMessage frame;
			frame.player_name = name;
			frame.silent = true;
			frame.text = _combat_manager.nextFrame(combat.entity, combat.context);
			result.push_back(frame);
			continue;
		}

		// nothing to do if it's the player turn or if the delay is not over
		else if (combat.turn != CombatTurn::ENTITY || now < combat.next_action_time)
			continue;

		// animation of mini games
		else if (combat.context.next_frame && combat.messages.empty()) {
			if (combat.context.next_frame > now)
				continue;

			animation_combat_logic(result, combat, name, now);

			continue;
		}

		// The queue is empty: the enemy plays and we fill the queue with what happened
		else if (combat.messages.empty()) {
			if (simulate_enemy_turn(combat, now))
				continue;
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
			// the player reads the instructions, the mini game starts with [ENTER]
			if ((combat.waiting_input || combat.context.next_frame) && combat.player->hasMinigamePause()) {
				combat.waiting_ready = true;
				result.push_back(message);

				CombatMessage press_enter;
				press_enter.player_name = name;
				press_enter.text = COMBAT_PRESS_ENTER;
				result.push_back(press_enter);
				continue;
			}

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

	// check if the entity is enemy or boss type
	if (entity_in_room->getType() != EnemyType::ENEMY && entity_in_room->getType() != EnemyType::BOSS) {
		print_log_warn("GasterManager", errEntityNotEnemy(player_name, entity->getName()));
		return ReturnState::ENTITY_NOT_ENEMY;
	}

	Enemy* enemy = dynamic_cast<Enemy*>(entity_in_room);
	if (enemy && enemy->hasBeenSpared()) {
		print_log_warn("GasterManager", errEntityHasBeenSpared(player_name, entity->getName()));
		return ReturnState::ENTITY_SPARED;
	}

	if (enemy && enemy->hasBeenDefeated()) {
		print_log_warn("GasterManager", errEntityHasBeenDefeated(player_name, entity->getName()));
		return ReturnState::ENTITY_DEFEATED;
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


const std::string			GasterManager::initCombat(const std::string &player_name) {
	const auto it = _combat_lists.find(player_name);
	if (it == _combat_lists.end()) {
		print_log_warn("GasterManager", errCombatNotStarted(player_name));
		return "";
	}

	return _combat_manager.initCombat(it->second.player, it->second.entity, it->second.context);
}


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
        // Not in the inventory: does this item exist in the game at all?
        if (_world_data.items.find(item_name) == _world_data.items.end()) {
            print_log_warn("GasterManager", errCantFindItem(item_name));
            return ITEM_NO;
        }
        print_log_warn("GasterManager", errItemNotInInventory(player_name, item_name));
        return ITEM_NO_INVENTORY;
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
	return logPlayerUseConsumable(item_name, hp_gained);
}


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


CombatStatus				GasterManager::checkCombatStatus(const std::string &player_name, std::string& rewards_msg) {
	std::string unused_killed_msg;
	return checkCombatStatus(player_name, rewards_msg, unused_killed_msg);
}


CombatStatus				GasterManager::checkCombatStatus(const std::string &player_name, std::string& rewards_msg, std::string& killed_msg) {
	const auto it = _combat_lists.find(player_name);
	if (it == _combat_lists.end()) {
		print_log_warn("GasterManager", errCantCheckNoCombat(player_name));
		return CombatStatus::NOTHING;
	}

	// Get the result of the combat
	CombatStatus result = _combat_manager.getCombatStatus(it->second.player, it->second.entity);

	bool flag = false;
	if (result == CombatStatus::PLAYER_LOSE) {
		// reset the enemy for the next combat
		Enemy* enemy = dynamic_cast<Enemy*>(it->second.entity);
		if (enemy) {
			enemy->changeAttackedState(false);
			enemy->setCanBeSparedState(false);
		}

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

		// last words of the enemy
		if (_dialogue_manager.hasKey(entity_id, "killed"))
			killed_msg = okTalk(it->second.entity->getName(), _dialogue_manager.getLine(entity_id, "killed").value_or(""));

		// the enemy stays in the world but can't be fought again
		if (enemy && _combat_manager.staysWhenDefeated(enemy)) {
			enemy->changeDefeatedState(true);
			enemy->changeAttackedState(false);
			enemy->setHealth(enemy->getMaxHealth());
			enemy->setCombat(false);
		}
		else {
			deleteEntity(it->second.entity);
			print_log("GasterManager", SuccessEntityDeleted(entity_id));
		}
		flag = true;
	}
	if (flag) {
		_combat_manager.finishCombat(it->second.player);
		_combat_lists.erase(it);
	}
	return result;
}


bool						GasterManager::canFlee(const std::string &player_name) {
	const auto it = _combat_lists.find(player_name);
	if (it == _combat_lists.end()) {
		print_log_warn("GasterManager", errCantAttackNoCombat(player_name));
		return false;
	}

	return _combat_manager.canFlee(it->second.entity);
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

	// spared: the enemy leaves the world, like when it is killed (a boss stays)
	if (enemy && enemy->hasBeenSpared() && enemy->getType() != EnemyType::BOSS) {
		std::string entity_id = enemy->getID();
		deleteEntity(enemy);
		print_log("GasterManager", SuccessEntityDeleted(entity_id));
	}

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

	if (it->second.waiting_input && it->second.messages.empty() && !it->second.waiting_ready)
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

	if (it->second.waiting_ready)
		return;

	if (it->second.entity->getBehavior() == EnemyBehavior::KAWKAW && it->second.context.minigame_deadline) {
		it->second.context.is_space_pressed = true;
		it->second.context.minigame_deadline = std::chrono::steady_clock::now();
	}

	else {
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
}


void						GasterManager::addMinigameMove(const std::string &player_name, Direction direction) {
	const auto it = _combat_lists.find(player_name);
	if (it == _combat_lists.end()) {
		print_log_warn("GasterManager", errCantAttackNoCombat(player_name));
		return;
	}

	// only during the attack of the enemy
	if (it->second.context.next_frame && !it->second.waiting_ready)
		_combat_manager.move(it->second.entity, it->second.context, direction);
}


// a mini game started by an act (player turn) waits for [ENTER]
bool						GasterManager::pauseActMinigame(const std::string &player_name) {
	const auto it = _combat_lists.find(player_name);
	if (it == _combat_lists.end()) {
		print_log_warn("GasterManager", errCantAttackNoCombat(player_name));
		return false;
	}

	if (!it->second.context.minigame_deadline || !it->second.player->hasMinigamePause())
		return false;

	it->second.waiting_ready = true;
	it->second.pause_start = std::chrono::steady_clock::now();
	return true;
}


// the player pressed [ENTER]: the timers start now
bool						GasterManager::startMinigame(const std::string &player_name) {
	const auto it = _combat_lists.find(player_name);
	if (it == _combat_lists.end()) {
		print_log_warn("GasterManager", errCantAttackNoCombat(player_name));
		return false;
	}

	CombatProgress& combat = it->second;
	if (!combat.waiting_ready)
		return false;

	const auto now = std::chrono::steady_clock::now();
	combat.waiting_ready = false;

	// mini game of an act: move the timers of the time of the pause
	if (combat.context.minigame_deadline) {
		const auto pause_time = now - combat.pause_start;
		*combat.context.minigame_deadline += pause_time;
		if (combat.context.next_number)
			*combat.context.next_number += pause_time;
	}

	else if (combat.waiting_input)
		combat.deadline = now + combat.input_time_limit;

	else if (combat.context.next_frame)
		combat.context.next_frame = now + std::chrono::milliseconds(FRAME_TIME_IN_MS);

	return true;
}


bool						GasterManager::setMinigamePause(const std::string &player_name, bool new_state) {
	Player* player = getPlayer(player_name);
	if (!player)	// already logged by getPlayer()
		return false;

	player->setMinigamePause(new_state);
	return true;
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


// ===========
// = PRIVATE =
// ===========
void	GasterManager::closeEnemyTurn(CombatProgress &combat) {
	// Only read the result here (no erase). The combat really ends when the queue is empty.
	combat.end_status = _combat_manager.getCombatStatus(combat.player, combat.entity);

	if (combat.end_status == CombatStatus::NOTHING) {
		combat.messages.push(_combat_manager.getCombatStats(combat.player, combat.entity));
		combat.messages.push(_dialogue_manager.getNeutralDialogue(combat.entity->getID()));
		combat.messages.push("- Your turn -");
	}

	else if (combat.end_status == CombatStatus::PLAYER_LOSE) {
		std::string lose_text = _combat_manager.getPlayerLoseText(combat.entity);
		if (!lose_text.empty())
			combat.messages.push(lose_text);
		combat.messages.push("You lose the combat.");
	}

	else
		combat.messages.push("You won the combat.");
}


bool	GasterManager::finishMinigame(std::vector<CombatMessage>& result, CombatProgress& combat, const std::string& player_name) {
	combat.context.minigame_deadline.reset();

	CombatMessage minigame_message;
	minigame_message.text = COMBAT_MINIGAME_END;
	minigame_message.player_name = player_name;
	result.push_back(minigame_message);

	CombatMessage resolve_message;
	resolve_message.text = _combat_manager.resolveMinigame(combat.entity, combat.context);
	resolve_message.player_name = player_name;
	result.push_back(resolve_message);

	if (combat.context.finish_combat) {
		std::string raw_reward_msg;
		trySpare(player_name, raw_reward_msg);

		CombatMessage finish_message;
		finish_message.text = _combat_manager.completeMinigame(combat.entity, combat.context);
		finish_message.player_name = player_name;
		result.push_back(finish_message);

		CombatMessage reward_message;
		reward_message.text = (!raw_reward_msg.empty()) ? raw_reward_msg : "GG";
		reward_message.player_name = player_name;
		result.push_back(reward_message);

		CombatMessage combat_finish_message;
		combat_finish_message.text = ACT_SUCCESS_SPARE;
		combat_finish_message.player_name = player_name;
		combat_finish_message.combat_over = true;
		result.push_back(combat_finish_message);

		return true;
	}

	CombatMessage change_turn;
	change_turn.text = changeCombatWhoTurn(player_name, CombatTurn::ENTITY);
	change_turn.player_name = player_name;
	result.push_back(change_turn);
	return false;
}


void	GasterManager::animation_combat_logic(std::vector<CombatMessage>& result, CombatProgress& combat, const std::string& player_name, std::chrono::steady_clock::time_point now) {
	combat.context.next_frame = now + std::chrono::milliseconds(FRAME_TIME_IN_MS);

	CombatMessage frame;
	frame.player_name = player_name;
	frame.silent = true;
	frame.text = _combat_manager.nextFrame(combat.entity, combat.context);
	result.push_back(frame);

	if (!combat.context.next_frame) {
		CombatMessage combat_resume;
		combat_resume.player_name = player_name;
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
}


bool	GasterManager::simulate_enemy_turn(CombatProgress& combat, std::chrono::steady_clock::time_point now) {
	int player_hp_before = combat.player->getHealth();

	// wait for the player input for an action
	if (combat.waiting_input) {

		// player still have time to perform his action, finish enemy turn
		if (now < combat.deadline)
			return true;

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

	// OR do the enemy action (attack, mini games ...)
	else {
		// get the enemy action
		EnemyTurnResult turn_result = _combat_manager.enemyTurn(combat.player, combat.entity, combat.context);

		// put each results of the action in the queue
		for (const std::string& msg : turn_result.messages)
			combat.messages.push(msg);

		// complex turn: enemy wait for player action (like mini game completed)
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

	return false;
}

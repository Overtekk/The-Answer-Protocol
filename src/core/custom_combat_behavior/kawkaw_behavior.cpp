/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   kawkaw_behavior.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 15:44:29 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/10 15:55:26 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <chrono>
# include <optional>
# include <tuple>
# include <string>
# include <vector>

# include "base_class/entities/Entity.hpp"
# include "base_class/entities/Enemy.hpp"
# include "base_class/entities/Player.hpp"
# include "core/CombatManager.hpp"
# include "core/CombatTypes.hpp"
# include "core/DialogueManager.hpp"
# include "core/custom_combat_behavior/MausBehavior.hpp"
# include "core/custom_combat_behavior/KawKawBehavior.hpp"
# include "config/config_messages.h"


# define NUMBER_OF_MAUS	120
# define MIN_NUMBER_OF_MOUSE_DURING_ATTACK	3
# define MAX_NUMBER_OF_MOUSE_DURING_ATTACK	11
# define TRACK_WIDTH	14
# define JUMP_FRAME	2
# define LANDING_FRAMES	2

# define MAX_NUMBER_FIND		20
# define MIN_NUMBER_FIND 		0
# define TIME_FOR_FIND_IN_SEC	60
# define CURE_NEEDED_TO_SPARE	5

# define ACT_FIND	"find"


// ============================================================================
// =====================       CONSTRUCTOR      ===============================
// ============================================================================
KawKawBehavior::KawKawBehavior(DialogueManager& dialogue_manager, CombatManager& combat_manager):
	CombatBehavior(dialogue_manager, combat_manager) {}


// ============================================================================
// =====================         PUBLIC      ==================================
// ============================================================================
EnemyTurnResult				KawKawBehavior::enemyTurn(Player* player, Entity* entity, CombatContext& context) {
	std::ignore = player;
	std::ignore = entity;

	EnemyTurnResult result;

	context.mause_pos.clear();
	context.jump_tick = 0;
	context.mause_hit = 0;

	int position = TRACK_WIDTH - 1;

	context.mause_attacking = _combat_manager.getRandomInt(MIN_NUMBER_OF_MOUSE_DURING_ATTACK, MAX_NUMBER_OF_MOUSE_DURING_ATTACK);

	for (int attacking_mause = 0; attacking_mause < context.mause_attacking ; attacking_mause++) {
		context.mause_pos.push_back(position);
		position += _combat_manager.getRandomInt(5, 9);
	}

	result.messages.push_back(MAUSE_GAME_START);
	context.next_frame = std::chrono::steady_clock::now();

	return result;
}


InputResult					KawKawBehavior::resolveEnemyTurn(Player* player, Entity *entity, CombatContext &context, const std::optional<std::string> &input) {
	InputResult result;

	std::ignore = input;

	int hit = context.mause_hit;

	int max_damage = ((player->getMaxHealth() / 3) * (NUMBER_OF_MAUS - context.maus_caught)) / NUMBER_OF_MAUS;
	int damage = (max_damage * hit) / context.mause_attacking;

	result.messages.push_back(_combat_manager.enemyDealDamage(player, entity, damage));

	return result;
}


std::string					KawKawBehavior::resolveMinigame(Enemy* enemy, CombatContext& context) {
	bool round_win = false;

	if (context.is_space_pressed && context.current_number == context.number_to_find) {
		context.cure_count += 1;
		round_win = true;
	}

	if (context.cure_count >= CURE_NEEDED_TO_SPARE && !enemy->getCanBeSparedState()) {
		context.cure_count = CURE_NEEDED_TO_SPARE;
		enemy->setCanBeSparedState(true);
		std::string spared_message = _dialogue_manager.getLine(enemy->getID(), "act_result_won").value_or("Good number!");
		return spared_message += " KawKaw is happy now!";
	}

	if (round_win)
		return _dialogue_manager.getLine(enemy->getID(), "act_result_won").value_or("Good number!");

	return _dialogue_manager.getLine(enemy->getID(), "act_result_failed").value_or("Failed!");
}


std::string					KawKawBehavior::nextFrame(CombatContext& context) {
	if (_combat_manager.getRandomInt(0, 5) == 0)
		context.current_number = _combat_manager.getRandomInt(MIN_NUMBER_FIND, MAX_NUMBER_FIND);
	else
		context.current_number++;

	if (context.current_number > MAX_NUMBER_FIND)
		context.current_number = 0;

	return "[ " + std::to_string(context.current_number) + " ]";
}

// ============================================================================
// =====================         PRIVATE      =================================
// ============================================================================
std::vector<std::string>	KawKawBehavior::getActionNames() const {
	return {ACT_FIND};
}


std::optional<ActReturn>	KawKawBehavior::actSpecific(Enemy* enemy, CombatContext& context, const std::string& action) {
	ActReturn result;

	// player need to find the right number in a range

	// not the good action
	if (action != ACT_FIND)
		return std::nullopt;

	// enemy can be spared
	if (enemy->getCanBeSparedState()) {
		result.message = "KawKaw is happy!";
		result.next_turn = false;
		return result;
	}

	context.is_space_pressed = false;
	context.minigame_deadline = std::chrono::steady_clock::now() + std::chrono::seconds(TIME_FOR_FIND_IN_SEC);

	context.number_to_find = _combat_manager.getRandomInt(MIN_NUMBER_FIND, MAX_NUMBER_FIND);


	context.current_number = _combat_manager.getRandomInt(MIN_NUMBER_FIND, MAX_NUMBER_FIND);
	context.next_number = std::chrono::steady_clock::now() + std::chrono::seconds(2);	// time to read

	result.message = "Find the number " + std::to_string(context.number_to_find) + "! Press [SPACE] when you see it.";

	result.next_turn = false;
	return result;
}


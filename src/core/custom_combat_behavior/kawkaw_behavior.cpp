/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   kawkaw_behavior.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 15:44:29 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/10 16:42:21 by roandrie         ###   ########.fr       */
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


# define MIN_PATH_LENGTH		15
# define MAX_PATH_LENGTH		30
# define FRAMES_PER_CELL		4	// time given for each cell of the path
# define PECK_STEPS_BACK		2
# define NOT_ESCAPED_DAMAGE		20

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

	context.crow_state = CrowState::SLEEP;
	context.crow_frames = _combat_manager.getRandomInt(6, 12);
	context.path_length = _combat_manager.getRandomInt(MIN_PATH_LENGTH, MAX_PATH_LENGTH);
	context.attack_frames = context.path_length * FRAMES_PER_CELL;
	context.heart_pos = 0;
	context.pecks = 0;
	context.has_moved = false;
	context.just_pecked = false;
	context.peck_done = false;

	result.messages.push_back("Play scarecrow! Press [SPACE] to reach the door, but NOT when KawKaw is watching!");
	result.messages.push_back(COMBAT_MINIGAME_START);
	context.next_frame = std::chrono::steady_clock::now();

	return result;
}


InputResult					KawKawBehavior::resolveEnemyTurn(Player* player, Entity *entity, CombatContext &context, const std::optional<std::string> &input) {
	std::ignore = input;

	InputResult result;
	bool escaped = context.heart_pos >= context.path_length - 1;

	int damage = context.pecks * entity->getAttackValue();
	if (!escaped)
		damage += NOT_ESCAPED_DAMAGE;

	if (escaped)
		result.messages.push_back("You slipped away!");
	else
		result.messages.push_back("KawKaw caught up with you!");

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
	// no attack running: this is the "find" mini game
	if (!context.next_frame) {
		if (_combat_manager.getRandomInt(0, 5) == 0)
			context.current_number = _combat_manager.getRandomInt(MIN_NUMBER_FIND, MAX_NUMBER_FIND);
		else
			context.current_number++;

		if (context.current_number > MAX_NUMBER_FIND)
			context.current_number = MIN_NUMBER_FIND;

		return "[ " + std::to_string(context.current_number) + " ]";
	}

	// attack
	context.attack_frames--;
	context.crow_frames--;

	// KawKaw changes state: sleep -> warn -> watch -> sleep
	if (context.crow_frames <= 0) {
		if (context.crow_state == CrowState::SLEEP) {
			context.crow_state = CrowState::WARN;
			context.crow_frames = 3;
		}
		else if (context.crow_state == CrowState::WARN) {
			context.crow_state = CrowState::WATCH;
			context.crow_frames = _combat_manager.getRandomInt(4, 7);
			context.peck_done = false;
		}
		else {
			context.crow_state = CrowState::SLEEP;
			context.crow_frames = _combat_manager.getRandomInt(6, 12);
		}
	}

	std::string frame = drawTrack(context);
	context.has_moved = false;
	context.just_pecked = false;

	// end of the attack
	if (context.heart_pos >= context.path_length - 1 || context.attack_frames <= 0)
		context.next_frame.reset();

	return frame;
}


void						KawKawBehavior::jump(CombatContext& context) {
	// moving while he watches: peck!
	if (context.crow_state == CrowState::WATCH) {
		if (context.peck_done)
			return;

		context.peck_done = true;
		context.just_pecked = true;
		context.pecks++;
		context.heart_pos -= PECK_STEPS_BACK;

		if (context.heart_pos < 0)
			context.heart_pos = 0;

		return;
	}

	if (!context.has_moved) {
		context.heart_pos++;
		context.has_moved = true;
	}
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


std::string					KawKawBehavior::drawTrack(const CombatContext& context) const {
	std::string frame = "[ ";

	if (context.just_pecked)
		frame += "💥";

	else if (context.crow_state == CrowState::SLEEP)
		frame += "💤";

	else if (context.crow_state == CrowState::WARN)
		frame += "❗";

	else
		frame += "👀";

	frame += " ";

	for (int i = 0; i < context.path_length; i++) {
		if (i == context.heart_pos)
			frame += "❤️";

		else if (i == context.path_length - 1)
			frame += "🚪";

		else
			frame += "🕳️";
	}

	return frame + " ]";
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   maus_behavior.cpp                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 15:44:29 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/29 14:34:00 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <algorithm>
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
# include "config/config_messages.h"


# define NUMBER_OF_MAUS	89
# define TIME_OF_PLAYER_ACT_IN_SEC	3
# define MIN_NUMBER_OF_MOUSE_DURING_ATTACK	3
# define MAX_NUMBER_OF_MOUSE_DURING_ATTACK	11
# define HARD_MIN_NUMBER_OF_MOUSE	7
# define HARD_MAX_NUMBER_OF_MOUSE	13
# define HARD_MAX_MOUSE_SPACE	7
# define HARD_MOUSE_PER_LEVEL	2
# define TRACK_WIDTH	14
# define JUMP_FRAME	2
# define LANDING_FRAMES	2

# define ACT_CATCH	"catch"


// ============================================================================
// =====================       CONSTRUCTOR      ===============================
// ============================================================================
MausBehavior::MausBehavior(DialogueManager& dialogue_manager, CombatManager& combat_manager):
	CombatBehavior(dialogue_manager, combat_manager) {}


// ============================================================================
// =====================         PUBLIC      ==================================
// ============================================================================
EnemyTurnResult				MausBehavior::enemyTurn(Player* player, Entity* entity, CombatContext& context) {
	std::ignore = player;
	std::ignore = entity;

	EnemyTurnResult result;

	context.mause_pos.clear();
	context.jump_tick = 0;
	context.mause_hit = 0;

	int position = TRACK_WIDTH - 1;

	if (context.hard_mode)
		context.mause_attacking = _combat_manager.getRandomInt(HARD_MIN_NUMBER_OF_MOUSE, HARD_MAX_NUMBER_OF_MOUSE) + context.hard_level * HARD_MOUSE_PER_LEVEL;
	else
		context.mause_attacking = _combat_manager.getRandomInt(MIN_NUMBER_OF_MOUSE_DURING_ATTACK, MAX_NUMBER_OF_MOUSE_DURING_ATTACK);

	for (int attacking_mause = 0; attacking_mause < context.mause_attacking ; attacking_mause++) {
		context.mause_pos.push_back(position);
		position += _combat_manager.getRandomInt(5, context.hard_mode ? std::max(5, HARD_MAX_MOUSE_SPACE - context.hard_level) : 9);
	}

	result.messages.push_back(MAUSE_GAME_START);
	context.next_frame = std::chrono::steady_clock::now();

	return result;
}


InputResult					MausBehavior::resolveEnemyTurn(Player* player, Entity *entity, CombatContext &context, const std::optional<std::string> &input) {
	InputResult result;

	std::ignore = input;

	int hit = context.mause_hit;

	int max_damage = ((player->getMaxHealth() / 3) * (NUMBER_OF_MAUS - context.maus_caught)) / NUMBER_OF_MAUS;
	int damage = (max_damage * hit) / context.mause_attacking;

	result.messages.push_back(_combat_manager.enemyDealDamage(player, entity, damage, context));

	return result;
}


std::string					MausBehavior::resolveMinigame(Enemy* enemy, CombatContext& context) {
	int mause_left = NUMBER_OF_MAUS - context.maus_caught;
	int caught = std::min(context.space_pressed, mause_left);

	context.maus_caught += caught;

	if (context.maus_caught >= NUMBER_OF_MAUS) {
		context.maus_caught = NUMBER_OF_MAUS;
		context.finish_combat = true;
		enemy->setCanBeSparedState(true);
	}

	if (context.space_pressed > 0) {
		std::string maus_caugth = _dialogue_manager.getLine(enemy->getID(), "act_result_won").value_or("");
		return maus_caugth + std::to_string(caught);
	}

	return _dialogue_manager.getLine(enemy->getID(), "act_result_failed").value_or("No mause caugth!");
}


std::string					MausBehavior::completeMinigame(Enemy *enemy, CombatContext &context) {
	std::ignore = context;

	return "All " + enemy->getName() + " are catched. There are no more left.";
}


std::string					MausBehavior::nextFrame(CombatContext &context) {
	for (int& position : context.mause_pos)
		position--;

	if (!context.mause_pos.empty() && context.mause_pos.front() < 0)
		context.mause_pos.erase(context.mause_pos.begin());

	if (context.mause_pos.empty())
		context.next_frame.reset();

	// hit
	if (!context.mause_pos.empty() && context.mause_pos.front() == 0 && context.jump_tick <= LANDING_FRAMES)
		context.mause_hit++;

	std::string track = drawTrack(context);

	if (context.jump_tick > 0)
		context.jump_tick--;

	return track;
}


void						MausBehavior::jump(CombatContext &context) {
	if (context.jump_tick == 0)
		context.jump_tick = JUMP_FRAME + LANDING_FRAMES;
}


// ============================================================================
// =====================         PRIVATE      =================================
// ============================================================================
std::vector<std::string>	MausBehavior::getActionNames() const {
	return {ACT_CATCH};
}


std::optional<ActReturn>	MausBehavior::actSpecific(Enemy* enemy, CombatContext& context, const std::string& action) {
	ActReturn result;

	// player need to press space to catch a maximum of maus during a certain time

	// not the good action
	if (action != ACT_CATCH)
		return std::nullopt;

	// enemy can be spared (but for this enemy, it will not appear)
	if (enemy->getCanBeSparedState()) {
		result.message = "There is no more maus.";
		result.next_turn = false;
		return result;
	}

	result.message = _dialogue_manager.getLine(enemy->getID(), "act_1").value_or("Press [(SPACE)] To Trap!!!");
	context.space_pressed = 0;
	context.minigame_deadline = std::chrono::steady_clock::now() + std::chrono::seconds(TIME_OF_PLAYER_ACT_IN_SEC);
	result.next_turn = false;
	return result;
}


const std::string			MausBehavior::getCheckStatus(Enemy* enemy, const CombatContext& context) const {
	std::string result;

	result = enemy->getName() + ": HP: " + std::to_string(enemy->getHealth()) + " | Attack: 1x(n)MAUS (" + std::to_string(NUMBER_OF_MAUS - context.maus_caught) + ") | ";

	if (enemy->getCanBeSparedState())
		result += _dialogue_manager.getCanSpareText(enemy->getID());

	else if (enemy->getMaxHealth() / 3 > enemy->getHealth())
		result += _dialogue_manager.getLowHPText(enemy->getID());

	else
		result += _dialogue_manager.getCheckDialogue(enemy->getID());

	return result;
}


std::string					MausBehavior::drawTrack(const CombatContext &context) const {
	std::string track = "[ ";

	for (int i = 0; i < TRACK_WIDTH; i++) {
		bool mouse = std::find(context.mause_pos.begin(), context.mause_pos.end(), i) != context.mause_pos.end();

		if (i == 0) {
			if (context.jump_tick > 0 && context.jump_tick > LANDING_FRAMES)
				track += "🔺";
			else if (mouse)
				track += "❌";
			else
				track += "❤️";
		}
		else {
			if (mouse)
				track += "🐁";
			else
				track += "▪️";
		}

		track += " ";
	}

	return track += "]";
}

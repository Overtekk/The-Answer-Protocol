/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   MausBehavior.cpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 15:44:29 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/08 10:12:13 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <chrono>
# include <optional>
# include <tuple>
# include <string>
# include <vector>

# include "core/custom_combat_behavior/MausBehavior.hpp"
# include "base_class/entities/Entity.hpp"
# include "base_class/entities/Enemy.hpp"
# include "base_class/entities/Player.hpp"
# include "core/CombatManager.hpp"
# include "core/CombatTypes.hpp"
# include "core/DialogueManager.hpp"


# define NUMBER_OF_MAUS	120
# define TIME_OF_PLAYER_ACT_IN_SEC	3
# define NUMBER_OF_MOUSE_DURING_ATTACK	5

# define ACT_CATCH	"catch"


// ============================================================================
// =====================       CONSTRUCTOR      ===============================
// ============================================================================
MausBehavior::MausBehavior(DialogueManager& dialogue_manager, CombatManager& combat_manager):
	CombatBehavior(dialogue_manager, combat_manager) {}


// ============================================================================
// =====================         PUBLIC      ==================================
// ============================================================================
EnemyTurnResult	MausBehavior::enemyTurn(Player* player, Entity* entity, CombatContext& context) {
	std::ignore = player;
	std::ignore = entity;
	std::ignore = context;

	EnemyTurnResult result;

	// int r_index;
	// r_index = _combat_manager.getRandomInt(0, 1);

	// if (r_index == 0) {
	// 	context.expected_dodge = DODGE_RIGHT;
	// 	result.messages.push_back("A syringe is coming from the LEFT! Type \"dodge left\" or \"dodge right\"!");
	// }
	// else {
	// 	context.expected_dodge = DODGE_LEFT;
	// 	result.messages.push_back("A syringe is coming from the RIGHT! Type \"dodge left\" or \"dodge right\"!");
	// }

	// result.waiting_input = true;

	// if (context.first_turn) {
	// 	result.time_limit = std::chrono::seconds(FIRST_TIME_DODGE_TIME_IN_SEC);
	// 	context.first_turn = false;
	// }
	// else
	// 	result.time_limit = std::chrono::seconds(DODGE_TIME_IN_SEC);

	return result;
}


InputResult	MausBehavior::resolveEnemyTurn(Player* player, Entity *entity, CombatContext &context, const std::optional<std::string> &input) {
	InputResult result;

	std::ignore = input;

	// // dodge success
	// if (input && *input == context.expected_dodge) {
	// 	result.messages.push_back("Dodged!");
	// 	return result;
	// }

	// // dodge failed
	// result.messages.push_back("FAILED. The syringe pricks you in the chest.");


	int hit = 0; // temp

	int max_damage = ((player->getMaxHealth() / 3) * (NUMBER_OF_MAUS - context.maus_caught)) / NUMBER_OF_MAUS;
	int damage = (max_damage * hit) / NUMBER_OF_MOUSE_DURING_ATTACK;

	result.messages.push_back(_combat_manager.enemyDealDamage(player, entity, damage));

	return result;
}

std::string	MausBehavior::resolveMinigame(Enemy* enemy, CombatContext& context) {
	context.maus_caught += context.space_pressed;

	if (context.maus_caught >= NUMBER_OF_MAUS) {
		context.maus_caught = NUMBER_OF_MAUS;
		context.finish_combat = true;
		enemy->setCanBeSparedState(true);
	}

	if (context.space_pressed > 0) {
		std::string maus_caugth = _dialogue_manager.getLine(enemy->getID(), "act_result_won").value_or("");
		return maus_caugth + std::to_string(context.maus_caught);
	}

	return _dialogue_manager.getLine(enemy->getID(), "act_result_failed").value_or("No mause caugth!");
}


std::string	MausBehavior::completeMinigame(Enemy *enemy, CombatContext &context) {
	std::ignore = context;

	return "All " + enemy->getName() + " are catched. There are no more left.";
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


const std::string	MausBehavior::getCheckStatus(Enemy* enemy, const CombatContext& context) const {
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

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   t.cpp                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 15:44:29 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/07 12:21:15 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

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

	std::ignore = player;
	std::ignore = entity;
	std::ignore = context;
	std::ignore = input;

	// // dodge success
	// if (input && *input == context.expected_dodge) {
	// 	result.messages.push_back("Dodged!");
	// 	return result;
	// }

	// // dodge failed
	// result.messages.push_back("FAILED. The syringe pricks you in the chest.");

	// int damage = entity->getAttackValue() * (CURE_NEEDED - context.cure_count) / CURE_NEEDED;
	// damage = std::max(1, damage);

	// result.messages.push_back(_combat_manager.enemyDealDamage(player, entity, damage));

	return result;
}


// ============================================================================
// =====================         PRIVATE      =================================
// ============================================================================
std::vector<std::string>	MausBehavior::getActionNames() const {
	return {"cure"};
}


std::optional<ActReturn>	MausBehavior::actSpecific(Enemy* enemy, CombatContext& context, const std::string& action) {
	ActReturn result;

	std::ignore = enemy;
	std::ignore = context;
	std::ignore = action;

	// // player have choosen a answer to a question (act 1 ... act 2 ... act 3)
	// if (context.pending_question.has_value()) {
	// 	for (size_t i = 0; i < context.pending_question->choices.size(); i++) {
	// 		if (action == std::to_string(i + 1)) {

	// 			// good answer
	// 			if (static_cast<int>(i + 1) == context.pending_question->correct) {
	// 				context.cure_count++;
	// 				result.message = _dialogue_manager.getLine(enemy->getID(), "act_" + std::to_string(context.cure_count)).value_or("Virovirokun looks better.");

	// 				if (context.cure_count >= CURE_NEEDED)
	// 					enemy->setCanBeSparedState(true);
	// 			}
	// 			// wrong answer
	// 			else {
	// 				int index;
	// 				index = _combat_manager.getRandomInt(0, static_cast<int>(FAILED_MSG.size() - 1));
	// 				result.message = FAILED_MSG[index];
	// 			}

	// 			context.pending_question.reset();
	// 			context.answer_deadline.reset();
	// 			return result;
	// 		}
	// 	}
	// }

	// // not the good action
	// if (action != "cure")
	// 	return std::nullopt;

	// // enemy can be spared so no need to have a new question
	// if (enemy->getCanBeSparedState()) {
	// 	result.message = "Virovirokun is already healthy!";
	// 	result.next_turn = false;
	// 	return result;
	// }

	// // choose a question only if no questions are choosen
	// if (!context.pending_question.has_value()) {
	// 	// everything i've been asked
	// 	if (context.asked_questions.size() >= QUESTIONS.size())
	// 		context.asked_questions.clear();

	// 	// get a random new index for a new question
	// 	int index;
	// 	do {
	// 		index = _combat_manager.getRandomInt(0, static_cast<int>(QUESTIONS.size()) - 1);
	// 	} while (std::find(context.asked_questions.begin(), context.asked_questions.end(), index) != context.asked_questions.end());

	// 	context.asked_questions.push_back(index);
	// 	context.pending_question = QUESTIONS[index];
	// 	context.answer_deadline = std::chrono::steady_clock::now() + + std::chrono::seconds(QUESTION_TIME_IN_SEC);;
	// }

	// result.message = format_question(*context.pending_question);
	// result.message += " | Answer with \"act 1/2/3\". You have " + std::to_string(QUESTION_TIME_IN_SEC) + " seconds to answer.";
	// result.next_turn = false;
	return result;
}

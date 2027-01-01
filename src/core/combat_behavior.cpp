/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   combat_behavior.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 11:15:54 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/29 14:03:31 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <cctype>
# include <chrono>
# include <optional>
# include <vector>
# include <string>

# include "core/CombatBehavior.hpp"
# include "core/CombatManager.hpp"
# include "core/CombatTypes.hpp"
# include "core/DialogueManager.hpp"
# include "base_class/entities/Enemy.hpp"


# define TIME_AFTER_CHECK_IN_SEC	3


// ============================================================================
// =====================       CONSTRUCTOR      ===============================
// ============================================================================
CombatBehavior::CombatBehavior(DialogueManager& dialogue_manager, CombatManager& combat_manager):
	_dialogue_manager(dialogue_manager),
	_combat_manager(combat_manager) {}


// ============================================================================
// =====================         PUBLIC      ==================================
// ============================================================================

ActReturn	CombatBehavior::act(Enemy* enemy, CombatContext& context, const std::string& action) {
	ActReturn result;

	if (hasDefaultCheck() && action == "check") {
		result.message = getCheckStatus(enemy, context);
		result.extra_delay = std::chrono::seconds(TIME_AFTER_CHECK_IN_SEC);
		return result;
	}

	std::optional<ActReturn> specific = actSpecific(enemy, context, action);
	if (specific)
		return *specific;

	std::vector<std::string> names;
	if (hasDefaultCheck())
		names.push_back("check");
	std::vector<std::string> more = getActionNames();
	names.insert(names.end(), more.begin(), more.end());

	result.message = getActListCommands(names);
	result.next_turn = false;
	return result;
}


// text added to the encounter dialogue (nothing by default)
std::string	CombatBehavior::getStartText(CombatContext&) {
	return "";
}


// Abstract
InputResult	CombatBehavior::resolveEnemyTurn(Player*, Entity*, CombatContext&, const std::optional<std::string>&) {
	return InputResult{};
}


std::string	CombatBehavior::resolveMinigame(Enemy*, CombatContext&) {
	return "";
}


std::string	CombatBehavior::completeMinigame(Enemy*, CombatContext&) {
	return "";
}


std::string	CombatBehavior::nextFrame(CombatContext&) {
	return "";
}


void		CombatBehavior::jump(CombatContext&) {}


void		CombatBehavior::move(CombatContext&, Direction) {}


bool		CombatBehavior::canFlee() const {
	return true;
}


// true if the enemy is not deleted when it is killed
bool		CombatBehavior::staysWhenDefeated() const {
	return false;
}


// text said by the enemy when the player dies (nothing by default)
std::string	CombatBehavior::getPlayerLoseText(Enemy*) const {
	return "";
}


// line said by the enemy when it has been spared (normal dialogues by default)
std::optional<std::string>	CombatBehavior::getSparedTalk(Enemy*) const {
	return std::nullopt;
}


// ============================================================================
// =====================         PRIVATE      =================================
// ============================================================================

// false if the enemy doesn't have the normal "act check"
bool				CombatBehavior::hasDefaultCheck() const {
	return true;
}


const std::string	CombatBehavior::getCheckStatus(Enemy* enemy, const CombatContext&) const {
	std::string result;

	result = enemy->getName() + ": HP: " + std::to_string(enemy->getHealth()) + " | Attack: " + std::to_string(enemy->getAttackValue()) + " | ";

	if (enemy->getCanBeSparedState())
		result += _dialogue_manager.getCanSpareText(enemy->getID());

	else if (enemy->getMaxHealth() / 3 > enemy->getHealth())
		result += _dialogue_manager.getLowHPText(enemy->getID());

	else
		result += _dialogue_manager.getCheckDialogue(enemy->getID());

	return result;
}


const std::string	CombatBehavior::getActListCommands(const std::vector<std::string>& available_actions) const {
	std::string result = "Actions: ";

	for (auto& action : available_actions) {
		std::string action_copy = action;
		for (char& c : action_copy)
			c = std::toupper(c);

		result += action_copy + ", ";
	}

	result.pop_back();
	result.pop_back();
	return result;
}

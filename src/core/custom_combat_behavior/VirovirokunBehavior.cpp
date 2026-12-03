/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   VirovirokunBehavior.cpp                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 15:44:29 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/03 15:54:32 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <optional>
# include <tuple>
# include <string>
# include <vector>

# include "core/custom_combat_behavior/VirovirokunBehavior.hpp"
# include "base_class/entities/Enemy.hpp"
# include "base_class/entities/Player.hpp"
# include "core/CombatManager.hpp"
# include "core/CombatTypes.hpp"
# include "core/DialogueManager.hpp"



// ============================================================================
// =====================       CONSTRUCTOR      ===============================
// ============================================================================
VirovirokunBehavior::VirovirokunBehavior(DialogueManager& dialogue_manager, CombatManager& combat_manager):
	CombatBehavior(dialogue_manager, combat_manager) {}


// ============================================================================
// =====================         PUBLIC      ==================================
// ============================================================================
EnemyTurnResult	VirovirokunBehavior::enemyTurn(Player* player, Entity* entity, CombatContext& context) {
	std::ignore = context;

	EnemyTurnResult result;

	result.messages.push_back(_combat_manager.enemyBasicAttack(player, entity));

	return result;
}


InputResult	VirovirokunBehavior::resolveEnemyTurn(Player *, Entity *entity, CombatContext &context, const std::optional<std::string> &input) {
	std::ignore = entity;
	std::ignore = context;
	std::ignore = input;

	return InputResult{};
}


// ============================================================================
// =====================         PRIVATE      =================================
// ============================================================================
std::vector<std::string>	VirovirokunBehavior::getActionNames() const {
	return {"cure"};
}


std::optional<ActReturn>	VirovirokunBehavior::actSpecific(Enemy* enemy, CombatContext& context, const std::string& action) {
	ActReturn result;
	std::ignore = context;
	std::ignore = enemy;
	std::ignore = action;

	return std::nullopt;
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   DefaultBehavior.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 11:36:35 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/03 15:45:14 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <optional>
# include <tuple>

# include "core/DefaultBehavior.hpp"
# include "config/config_messages.h"
# include "core/CombatBehavior.hpp"
# include "core/CombatManager.hpp"
# include "core/CombatTypes.hpp"
# include "core/DialogueManager.hpp"



// ============================================================================
// =====================       CONSTRUCTOR      ===============================
// ============================================================================
DefaultBehavior::DefaultBehavior(DialogueManager& dialogue_manager, CombatManager& combat_manager):
	CombatBehavior(dialogue_manager, combat_manager) {}


// ============================================================================
// =====================         PUBLIC      ==================================
// ============================================================================
EnemyTurnResult	DefaultBehavior::enemyTurn(Player* player, Entity* entity, CombatContext& context) {
	std::ignore = context;

	EnemyTurnResult result;

	_combat_manager.setRandomSparedStatus(entity);
	result.messages.push_back(_combat_manager.enemyBasicAttack(player, entity));

	return result;
}


// ============================================================================
// =====================         PRIVATE      =================================
// ============================================================================
std::vector<std::string>	DefaultBehavior::getActionNames() const {
	return {"talk"};
}


std::optional<ActReturn>	DefaultBehavior::actSpecific(Enemy* enemy, CombatContext& context, const std::string& action) {
	ActReturn result;
	std::ignore = context;

	if (action == "talk")
		result.message = actDefaultActTalk(enemy->getName());
	else
		return std::nullopt;

	return result;
}

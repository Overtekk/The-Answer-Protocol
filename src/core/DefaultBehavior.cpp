/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   DefaultBehavior.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 11:36:35 by roandrie          #+#    #+#             */
/*   Updated: 2026/11/30 11:44:21 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <optional>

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
std::string	DefaultBehavior::enemyTurn(Player* player, Entity* entity, CombatContext& context) {
	_combat_manager.setRandomSparedStatus(entity);
	return _combat_manager.enemyBasicAttack(player, entity);
}


// ============================================================================
// =====================         PRIVATE      =================================
// ============================================================================
std::vector<std::string>	DefaultBehavior::getActionNames() const {
	return {"talk"};
}


std::optional<ActReturn>	DefaultBehavior::actSpecific(Enemy* enemy, CombatContext& context, const std::string& action) {
	ActReturn result;

	if (action == "talk")
		result.message = actDefaultActTalk(enemy->getName());

	return std::nullopt;
}

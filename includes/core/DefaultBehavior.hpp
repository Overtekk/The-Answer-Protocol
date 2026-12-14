/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   DefaultBehavior.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 11:32:28 by roandrie          #+#    #+#             */
/*   Updated: 2026/11/30 14:55:30 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

# include <optional>
# include <vector>

# include "core/CombatBehavior.hpp"
# include "core/CombatTypes.hpp"

class Enemy;
class Player;
class Entity;
class DialogueManager;
class CombatManager;


class DefaultBehavior : public CombatBehavior {
	public :
		DefaultBehavior(DialogueManager& dialogue_manager, CombatManager& combat_manager);
		~DefaultBehavior() override = default;

		EnemyTurnResult	enemyTurn(Player* player, Entity* entity, CombatContext& context) override;

	protected :
		std::vector<std::string>	getActionNames() const override;
		std::optional<ActReturn>	actSpecific(Enemy* enemy, CombatContext& context, const std::string& action) override;
};

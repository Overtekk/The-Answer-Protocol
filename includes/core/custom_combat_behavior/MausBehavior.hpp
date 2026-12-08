/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   MausBehavior.hpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 15:41:03 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/08 14:17:17 by roandrie         ###   ########.fr       */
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


class MausBehavior : public CombatBehavior {
	private :
		std::string	drawTrack(const CombatContext& context) const;

	public :
		MausBehavior(DialogueManager& dialogue_manager, CombatManager& combat_manager);
		~MausBehavior() override = default;

		EnemyTurnResult	enemyTurn(Player* player, Entity* entity, CombatContext& context) override;

		InputResult				resolveEnemyTurn(Player*, Entity* entity, CombatContext& context, const std::optional<std::string>& input) override;
		virtual std::string		resolveMinigame(Enemy* enemy, CombatContext& context) override;

		virtual std::string		completeMinigame(Enemy* enemy, CombatContext& context) override;
		virtual std::string		nextFrame(CombatContext& context) override;
		virtual void			jump(CombatContext& context) override;

	protected :
		std::vector<std::string>	getActionNames() const override;
		std::optional<ActReturn>	actSpecific(Enemy* enemy, CombatContext& context, const std::string& action) override;
		virtual const std::string	getCheckStatus(Enemy* enemy, const CombatContext& context) const override;
};

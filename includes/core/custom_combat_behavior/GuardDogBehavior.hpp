/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   GuardDogBehavior.hpp                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 14:21:09 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/26 16:42:57 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

# include <optional>
# include <string>
# include <vector>

# include "core/CombatBehavior.hpp"
# include "core/CombatTypes.hpp"

class Enemy;
class Player;
class Entity;
class DialogueManager;
class CombatManager;


class GuardDogBehavior : public CombatBehavior {
	private :
		std::string	drawTrack(const CombatContext& context) const;

	public :
		GuardDogBehavior(DialogueManager& dialogue_manager, CombatManager& combat_manager);
		~GuardDogBehavior() override = default;

		EnemyTurnResult	enemyTurn(Player* player, Entity* entity, CombatContext& context) override;

		InputResult				resolveEnemyTurn(Player*, Entity* entity, CombatContext& context, const std::optional<std::string>& input) override;

		virtual std::string		nextFrame(CombatContext& context) override;
		virtual void			jump(CombatContext& context) override;

	protected :
		std::vector<std::string>	getActionNames() const override;
		std::optional<ActReturn>	actSpecific(Enemy* enemy, CombatContext& context, const std::string& action) override;
		virtual const std::string	getCheckStatus(Enemy* enemy, const CombatContext& context) const override;
};

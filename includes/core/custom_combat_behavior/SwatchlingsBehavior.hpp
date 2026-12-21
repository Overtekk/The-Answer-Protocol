/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   SwatchlingsBehavior.hpp                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 14:12:37 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/21 15:52:11 by roandrie         ###   ########.fr       */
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


class SwatchlingsBehavior : public CombatBehavior {
	private :
		// outfits
		void		initOutfits(CombatContext& context) const;
		int			getColorsDistance(const CombatContext& context) const;
		ActReturn	checkOutfit(Enemy* enemy, const CombatContext& context, int index) const;
		ActReturn	changeOutfit(Enemy* enemy, CombatContext& context, int index, bool warm) const;

		// attack
		void		spawnWave(CombatContext& context) const;
		void		spawnBomb(CombatContext& context, bool aim_player) const;
		void		explodeBomb(CombatContext& context, Bomb& bomb) const;
		std::string	drawGrid(const CombatContext& context) const;

	public :
		SwatchlingsBehavior(DialogueManager& dialogue_manager, CombatManager& combat_manager);
		~SwatchlingsBehavior() override = default;

		std::string		getStartText(CombatContext& context) override;

		EnemyTurnResult	enemyTurn(Player* player, Entity* entity, CombatContext& context) override;

		InputResult				resolveEnemyTurn(Player*, Entity* entity, CombatContext& context, const std::optional<std::string>& input) override;

		virtual std::string		nextFrame(CombatContext& context) override;
		virtual void			move(CombatContext& context, Direction direction) override;

	protected :
		bool						hasDefaultCheck() const override;
		std::vector<std::string>	getActionNames() const override;
		std::optional<ActReturn>	actSpecific(Enemy* enemy, CombatContext& context, const std::string& action) override;
};

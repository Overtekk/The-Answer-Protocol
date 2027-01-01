/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   KRoundBehavior.hpp                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 10:11:52 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/29 13:50:53 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

# include <optional>
# include <string>
# include <vector>

# include "core/CombatBehavior.hpp"
# include "core/CombatTypes.hpp"
# include "config/Enums.hpp"

class Enemy;
class Player;
class Entity;
class DialogueManager;
class CombatManager;


class KRoundBehavior : public CombatBehavior {
	private :
		int			getLevel(const CombatContext& context) const;
		int			getCheckStage(const CombatContext& context) const;

		// track: roll and boomerang
		void		initRoll(CombatContext& context);
		void		initBoomerang(CombatContext& context);
		std::string	nextTrackFrame(CombatContext& context);
		std::string	drawTrack(const CombatContext& context) const;

		// lanes
		void		initLanes(CombatContext& context);
		std::string	nextLanesFrame(CombatContext& context);
		std::string	drawLanes(const CombatContext& context) const;

		// grid: knights
		void		initKnights(CombatContext& context);
		void		spawnKnights(CombatContext& context);
		bool		isAttacked(const CombatContext& context, int row, int col) const;
		bool		hasSafeCell(const CombatContext& context) const;
		std::string	nextKnightsFrame(CombatContext& context);
		std::string	drawKnights(const CombatContext& context) const;

	public :
		KRoundBehavior(DialogueManager& dialogue_manager, CombatManager& combat_manager);
		~KRoundBehavior() override = default;

		EnemyTurnResult	enemyTurn(Player* player, Entity* entity, CombatContext& context) override;

		InputResult				resolveEnemyTurn(Player*, Entity* entity, CombatContext& context, const std::optional<std::string>& input) override;

		virtual std::string		nextFrame(CombatContext& context) override;
		virtual void			jump(CombatContext& context) override;
		virtual void			move(CombatContext& context, Direction direction) override;

		std::optional<std::string>	getSparedTalk(Enemy* enemy) const override;

	protected :
		std::vector<std::string>	getActionNames() const override;
		std::optional<ActReturn>	actSpecific(Enemy* enemy, CombatContext& context, const std::string& action) override;
		virtual const std::string	getCheckStatus(Enemy* enemy, const CombatContext& context) const override;
};

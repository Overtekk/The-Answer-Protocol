/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   QueenBehavior.hpp                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 11:32:01 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/29 14:23:01 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

# include <memory>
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


class QueenBehavior : public CombatBehavior {
	private :
		// the attacks of the other enemies, in hard mode
		std::unique_ptr<CombatBehavior>	_bombs;
		std::unique_ptr<CombatBehavior>	_bones;
		std::unique_ptr<CombatBehavior>	_rolls;
		std::unique_ptr<CombatBehavior>	_syringe;
		std::unique_ptr<CombatBehavior>	_crow;
		std::unique_ptr<CombatBehavior>	_mice;

		CombatBehavior*	getAttack(const CombatContext& context) const;
		EnemyTurnResult				chooseAttack(Player* player, Entity* entity, CombatContext& context);
		std::optional<std::string>	updatePhase(Entity* entity, CombatContext& context);

		// acid bottles
		EnemyTurnResult	acidTurn(Entity* entity, CombatContext& context);
		InputResult		resolveAcid(Player* player, Entity* entity, CombatContext& context);
		std::string		nextAcidFrame(CombatContext& context);
		void			spawnBottle(CombatContext& context);
		std::string		drawAcid(const CombatContext& context) const;

	public :
		QueenBehavior(DialogueManager& dialogue_manager, CombatManager& combat_manager);
		~QueenBehavior() override;

		EnemyTurnResult	enemyTurn(Player* player, Entity* entity, CombatContext& context) override;

		InputResult				resolveEnemyTurn(Player* player, Entity* entity, CombatContext& context, const std::optional<std::string>& input) override;

		virtual std::string		nextFrame(CombatContext& context) override;
		virtual void			jump(CombatContext& context) override;
		virtual void			move(CombatContext& context, Direction direction) override;

		bool					canFlee() const override;
		bool					staysWhenDefeated() const override;
		std::string				getPlayerLoseText(Enemy* enemy) const override;

	protected :
		std::vector<std::string>	getActionNames() const override;
		std::optional<ActReturn>	actSpecific(Enemy* enemy, CombatContext& context, const std::string& action) override;
};

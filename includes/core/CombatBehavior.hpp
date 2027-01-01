/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   CombatBehavior.hpp                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 11:03:56 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/29 14:04:44 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

# include <optional>
# include <string>
# include <vector>

# include "core/CombatTypes.hpp"
# include "config/Enums.hpp"

class DialogueManager;
class CombatManager;
class Enemy;
class Player;
class Entity;


class	CombatBehavior {
	protected :
		DialogueManager&	_dialogue_manager;
		CombatManager&		_combat_manager;

		virtual const std::string	getCheckStatus(Enemy* enemy, const CombatContext& context) const;
		const std::string	getActListCommands(const std::vector<std::string>& actions) const;

	public :
		// Constructor
		CombatBehavior(DialogueManager& dialogue_manager, CombatManager& combat_manager);
		// Destructor
		virtual ~CombatBehavior() = default;

		virtual std::string	getStartText(CombatContext& context);

		ActReturn	act(Enemy* enemy, CombatContext& context, const std::string& action);

		virtual EnemyTurnResult	enemyTurn(Player* player, Entity* entity, CombatContext& context) = 0;
		virtual InputResult		resolveEnemyTurn(Player*, Entity* entity, CombatContext& context, const std::optional<std::string>& input);
		virtual std::string		resolveMinigame(Enemy* enemy, CombatContext& context);

		virtual std::string		completeMinigame(Enemy* enemy, CombatContext& context);
		virtual std::string		nextFrame(CombatContext& context);
		virtual void			jump(CombatContext& context);
		virtual void			move(CombatContext& context, Direction direction);

		virtual bool						canFlee() const;
		virtual bool						staysWhenDefeated() const;
		virtual std::string					getPlayerLoseText(Enemy* enemy) const;
		virtual std::optional<std::string>	getSparedTalk(Enemy* enemy) const;

	protected :
		virtual bool						hasDefaultCheck() const;
		virtual std::vector<std::string>	getActionNames() const = 0;
		virtual std::optional<ActReturn>	actSpecific(Enemy* enemy, CombatContext& context, const std::string& action) = 0;
};

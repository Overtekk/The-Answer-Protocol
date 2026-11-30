/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   CombatManager.hpp                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/30 16:07:55 by roandrie          #+#    #+#             */
/*   Updated: 2026/11/30 10:28:22 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

# include <string>
# include <random>
# include <vector>

# include "base_class/entities/Enemy.hpp"
# include "base_class/entities/Player.hpp"
# include "base_class/entities/Entity.hpp"
# include "core/DialogueManager.hpp"
# include "config/Enums.hpp"


struct ActReturn {
	std::string	message;
	bool	next_turn = true;
};


class CombatManager {
	private :
		DialogueManager&	_dialogue_manager;

		inline static constexpr float	BONUS_CHANCE_MULTIPLIER = 0.66f;
		inline static constexpr float	BASE_LUCK_FLEE = 0.5f;
		inline static constexpr float	BASE_RATIO_ENEMY_HP_FLEE = 20.0f;
		inline static constexpr float	BASE_RATIO_PLAYER_HP_FLEE = 15.0f;
		inline static constexpr float	MIN_FLEE_CHANCE = 20.0f;
		inline static constexpr float	MAX_FLEE_CHANCE = 90.0f;
		std::mt19937	_rng;

		// - Methods -
		bool				setRandomSparedStatus(Entity* entity);
		const std::string	getCheckStatus(Enemy* enemy);
		const std::string	getActListCommands(const std::vector<std::string>& available_actions);
		ActReturn			actDefault(Enemy* enemy, const std::string& action);
		ActReturn			ActVirovirokun(Enemy* enemy, const std::string& action);

	public :
		// --- CONSTRUCTOR ---
		CombatManager(DialogueManager& dialogue_manager);
		// --- DESTRUCTOR ---
		~CombatManager() = default;

		// INIT & FINISH
		const std::string	initCombat(Player* player, Entity* entity);
		void				finishCombat(Player* player);

		// COMBAT STATUS
		const std::string	getCombatStats(Player* player, Entity* entity) const;
		CombatStatus		getCombatStatus(Player* player, Entity* entity) const;

		// ATTACK
		const std::string	playerBasicAttack(Player* player, Entity* entity);
		const std::string	enemyBasicAttack(Player* player, Entity* entity);

		// ACT
		ActReturn	enemyAct(Entity* entity, const std::string& action);

		// TURN
		const std::string	enemyTurn(Player* player, Entity* entity);

		// SPARE
		bool	trySpare(Entity* entity);

		// RUNAWAY
		bool	tryFlee(Player* player, Entity* entity);

		// REWARDS
		const std::string	rewardsPlayer(Player* player, Enemy* enemy);
};

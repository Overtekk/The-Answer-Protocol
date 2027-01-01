/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   CombatManager.hpp                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/30 16:07:55 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/29 14:34:00 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

# include <memory>
# include <unordered_map>
# include <string>
# include <random>
# include <string>
# include <optional>

# include "base_class/entities/Enemy.hpp"
# include "base_class/entities/Player.hpp"
# include "base_class/entities/Entity.hpp"
# include "core/CombatBehavior.hpp"
# include "core/DialogueManager.hpp"
# include "core/CombatTypes.hpp"
# include "config/Enums.hpp"


class CombatManager {
	private :
		DialogueManager&	_dialogue_manager;
		std::unordered_map<EnemyBehavior, std::unique_ptr<CombatBehavior>>	_behaviors;

		inline static constexpr float	BONUS_CHANCE_MULTIPLIER = 3.0f;
		inline static constexpr float	BASE_LUCK_FLEE = 0.5f;
		inline static constexpr float	BASE_RATIO_ENEMY_HP_FLEE = 20.0f;
		inline static constexpr float	BASE_RATIO_PLAYER_HP_FLEE = 15.0f;
		inline static constexpr float	MIN_FLEE_CHANCE = 20.0f;
		inline static constexpr float	MAX_FLEE_CHANCE = 90.0f;
		std::mt19937	_rng;

		// - Methods -
		CombatBehavior&		getBehavior(EnemyBehavior behavior) const;

	public :
		// --- CONSTRUCTOR ---
		CombatManager(DialogueManager& dialogue_manager);
		// --- DESTRUCTOR ---
		~CombatManager() = default;

		// INIT & FINISH
		const std::string	initCombat(Player* player, Entity* entity, CombatContext& context);
		void				finishCombat(Player* player);

		// COMBAT STATUS
		const std::string	getCombatStats(Player* player, Entity* entity) const;
		CombatStatus		getCombatStatus(Player* player, Entity* entity) const;
		bool				setRandomSparedStatus(Entity* entity);

		// ATTACK
		const std::string	playerBasicAttack(Player* player, Entity* entity);
		const std::string	enemyBasicAttack(Player* player, Entity* entity);
		const std::string	enemyDealDamage(Player* player, Entity* entity, int raw_damage, int bonus_damage = 0, int damage_cap = 0);
		const std::string	enemyDealDamage(Player* player, Entity* entity, int raw_damage, const CombatContext& context);

		// ACT
		ActReturn			enemyAct(Entity* entity, CombatContext& context, const std::string& action);

		// TURN
		EnemyTurnResult		enemyTurn(Player* player, Entity* entity, CombatContext& context);
		InputResult			enemyResolve(Player* player, Entity* entity, CombatContext& context, const std::optional<std::string>& input);
		const std::string	resolveMinigame(Entity* entity, CombatContext& context);
		const std::string	completeMinigame(Entity* entity, CombatContext& context);
		const std::string	nextFrame(Entity* entity, CombatContext& context);
		void				jump(Entity* entity, CombatContext& context);
		void				move(Entity* entity, CombatContext& context, Direction direction);
		bool				canFlee(Entity* entity) const;
		bool				staysWhenDefeated(Entity* entity) const;
		const std::string	getPlayerLoseText(Entity* entity) const;
		std::optional<std::string>	getSparedTalk(Entity* entity) const;

		// SPARE
		bool				trySpare(Entity* entity);

		// RUNAWAY
		bool				tryFlee(Player* player, Entity* entity);

		// REWARDS
		const std::string	rewardsPlayer(Player* player, Enemy* enemy);

		// HELPER
		int					getRandomInt(int min, int max);

};

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   combat_manager.cpp                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/30 16:10:21 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/29 14:34:00 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <algorithm>
# include <memory>
# include <random>
# include <string>

# include "base_class/entities/Player.hpp"
# include "base_class/entities/Entity.hpp"
# include "base_class/entities/Enemy.hpp"
# include "core/CombatManager.hpp"
# include "core/DefaultBehavior.hpp"
# include "core/DialogueManager.hpp"
# include "core/CombatTypes.hpp"
#include "core/custom_combat_behavior/KawKawBehavior.hpp"
# include "core/custom_combat_behavior/VirovirokunBehavior.hpp"
# include "core/custom_combat_behavior/MausBehavior.hpp"
# include "core/custom_combat_behavior/SwatchlingsBehavior.hpp"
# include "core/custom_combat_behavior/GuardDogBehavior.hpp"
# include "core/custom_combat_behavior/KRoundBehavior.hpp"
# include "core/custom_combat_behavior/QueenBehavior.hpp"
# include "config/Enums.hpp"
# include "config/config_messages.h"


// ============================================================================
// =====================       CONSTRUCTOR      ===============================
// ============================================================================
CombatManager::CombatManager(DialogueManager& dialogue_manager):
	_dialogue_manager(dialogue_manager),
	_rng(std::random_device{}()) {
		_behaviors[EnemyBehavior::BASIC] = std::make_unique<DefaultBehavior>(_dialogue_manager, *this);
		_behaviors[EnemyBehavior::VIROVIROKUN] = std::make_unique<VirovirokunBehavior>(_dialogue_manager, *this);
		_behaviors[EnemyBehavior::MAUS] = std::make_unique<MausBehavior>(_dialogue_manager, *this);
		_behaviors[EnemyBehavior::KAWKAW] = std::make_unique<KawKawBehavior>(_dialogue_manager, *this);
		_behaviors[EnemyBehavior::SWATCHLINGS] = std::make_unique<SwatchlingsBehavior>(_dialogue_manager, *this);
		_behaviors[EnemyBehavior::GUARD_DOG] = std::make_unique<GuardDogBehavior>(_dialogue_manager, *this);
		_behaviors[EnemyBehavior::K_ROUND] = std::make_unique<KRoundBehavior>(_dialogue_manager, *this);
		_behaviors[EnemyBehavior::QUEEN] = std::make_unique<QueenBehavior>(_dialogue_manager, *this);
	}


// ============================================================================
// =====================         PUBLIC      ==================================
// ============================================================================
// INIT & FINISH
const std::string	CombatManager::initCombat(Player* player, Entity* entity, CombatContext& context) {
	player->setCombat(true);
	entity->setCombat(true);

	return _dialogue_manager.getEncounterDialogue(entity->getID()) + getBehavior(entity->getBehavior()).getStartText(context);
}


void				CombatManager::finishCombat(Player *player) { player->setCombat(false); }


// COMBAT STATUS
const std::string	CombatManager::getCombatStats(Player *player, Entity *entity) const {
	std::string result = "{ YOU: HP: ";

	std::string name = entity->getName();

	Enemy* enemy = dynamic_cast<Enemy*>(entity);
	if (enemy && enemy->getCanBeSparedState())
		name = "~" + name + "~";

	result += std::to_string(player->getHealth());
	result += "/";
	result += std::to_string(player->getMaxHealth());
	result += " | " + name + ": HP: ";
	result += std::to_string(entity->getHealth());
	result += "/";
	result += std::to_string(entity->getMaxHealth());
	result += " }";

	return result;
}


CombatStatus		CombatManager::getCombatStatus(Player *player, Entity *entity) const {
	if (player->getHealth() <= 0)
		return CombatStatus::PLAYER_LOSE;
	else if (entity->getHealth() <= 0)
		return CombatStatus::ENTITY_LOSE;
	return CombatStatus::NOTHING;
}


// ATTACK
const std::string	CombatManager::playerBasicAttack(Player *player, Entity *entity) {
	// player chance
	float bonus_chance = std::clamp((player->getLuck() * BONUS_CHANCE_MULTIPLIER), 0.0f, 100.0f);

	// get the weapon of the player
	Item* player_weapon = player->getEquippedWeapon();
	int bonus = 0;
	if (!player_weapon)
		bonus = 0;
	else {
		// get bonus stats of weapon
		if (player_weapon->getBonusMax() > 0) {
			std::uniform_int_distribution<int> roll_bonus(player_weapon->getBonusMin(), player_weapon->getBonusMax());
			std::uniform_int_distribution<int> roll_100(0, 99);
			if (roll_100(_rng) < bonus_chance)
				bonus = roll_bonus(_rng);
		}
	}

	int damage = player->getAttackValue();
	damage += bonus;

	int result = (entity->getHealth() - damage);
	entity->setHealth(result);

	Enemy* enemy = dynamic_cast<Enemy*>(entity);
	if (enemy && enemy->hasBeenAttacked() == false)
		enemy->changeAttackedState(true);

	return actPlayerAttack(entity->getName(), damage, bonus);
}


const std::string	CombatManager::enemyBasicAttack(Player *player, Entity *entity) {
	return enemyDealDamage(player, entity, entity->getAttackValue());
}


// the bonus and the limit of the damage are in the context (harder enemies)
const std::string	CombatManager::enemyDealDamage(Player *player, Entity *entity, int raw_damage, const CombatContext& context) {
	return enemyDealDamage(player, entity, raw_damage, context.bonus_damage, context.damage_cap);
}


const std::string	CombatManager::enemyDealDamage(Player *player, Entity *entity, int raw_damage, int bonus_damage, int damage_cap) {
	// player chance
	float bonus_chance = std::clamp((player->getLuck() * BONUS_CHANCE_MULTIPLIER), 0.0f, 100.0f);

	if (raw_damage <= 0)
		return actEnemyNoDamage(entity->getName());

	// get random value from player defense
	int player_defense = 0;
	if (player->getDefense() > 0) {
		std::uniform_int_distribution<int> roll_bonus(0, player->getDefense());
		std::uniform_int_distribution<int> roll_100(0, 99);
		if (roll_100(_rng) < bonus_chance) {
			player_defense = roll_bonus(_rng);
		}
	}

	// the bonus of a harder enemy is added after the limit
	if (damage_cap <= 0)
		damage_cap = player->getMaxHealth() / 3;
	raw_damage = std::min(raw_damage, damage_cap) + bonus_damage;

	int total_damage = raw_damage - player_defense;

	if (total_damage > 0) {
		player->setHealth(player->getHealth() - total_damage);
		return actEnemyAttack(entity->getName(), total_damage);
	}
	return actPlayerBlocked(entity->getName());
}


// ACT
ActReturn			CombatManager::enemyAct(Entity *entity, CombatContext& context, const std::string& action) {
	ActReturn	result;

	Enemy* enemy = dynamic_cast<Enemy*>(entity);
	if (!enemy)
		return result;

	return getBehavior(entity->getBehavior()).act(enemy, context, action);
}


// TURN
EnemyTurnResult		CombatManager::enemyTurn(Player* player, Entity* entity, CombatContext& context) {
	return getBehavior(entity->getBehavior()).enemyTurn(player, entity, context);
}


InputResult			CombatManager::enemyResolve(Player *player, Entity *entity, CombatContext &context, const std::optional<std::string> &input) {
	return getBehavior(entity->getBehavior()).resolveEnemyTurn(player, entity, context, input);
}


const std::string	CombatManager::resolveMinigame(Entity *entity, CombatContext &context) {
	Enemy* enemy = dynamic_cast<Enemy*>(entity);
	if (!enemy)
		return "";

	return getBehavior(entity->getBehavior()).resolveMinigame(enemy, context);
}


const std::string	CombatManager::completeMinigame(Entity *entity, CombatContext &context) {
	Enemy* enemy = dynamic_cast<Enemy*>(entity);
	if (!enemy)
		return "";

	return getBehavior(entity->getBehavior()).completeMinigame(enemy, context);
}


const std::string	CombatManager::nextFrame(Entity *entity, CombatContext &context) {
	return getBehavior(entity->getBehavior()).nextFrame(context);
}


void				CombatManager::jump(Entity *entity, CombatContext &context) {
	return getBehavior(entity->getBehavior()).jump(context);
}


void				CombatManager::move(Entity *entity, CombatContext &context, Direction direction) {
	return getBehavior(entity->getBehavior()).move(context, direction);
}


bool				CombatManager::canFlee(Entity *entity) const {
	return getBehavior(entity->getBehavior()).canFlee();
}


bool				CombatManager::staysWhenDefeated(Entity *entity) const {
	return getBehavior(entity->getBehavior()).staysWhenDefeated();
}


const std::string	CombatManager::getPlayerLoseText(Entity *entity) const {
	Enemy* enemy = dynamic_cast<Enemy*>(entity);
	if (!enemy)
		return "";

	return getBehavior(entity->getBehavior()).getPlayerLoseText(enemy);
}


std::optional<std::string>	CombatManager::getSparedTalk(Entity *entity) const {
	Enemy* enemy = dynamic_cast<Enemy*>(entity);
	if (!enemy)
		return std::nullopt;

	return getBehavior(entity->getBehavior()).getSparedTalk(enemy);
}


// SPARE
bool				CombatManager::trySpare(Entity *entity) {
	Enemy* enemy = dynamic_cast<Enemy*>(entity);
	if (!enemy)
		return false;

	if (enemy->getCanBeSparedState()) {
		enemy->changeSparedState(true);
		return true;
	}

	return false;
}


// RUNAWAY
bool				CombatManager::tryFlee (Player *player, Entity *entity) {
	// base chance
	float flee_base_chance = 50.0f;
	// calculate fluctuations:
	// - add player chance
	// - add ratio enemy based on health (more health = less chance)
	// - add ratio player based on health (less health = more chance)
	float player_bonus_chance = player->getLuck() * BASE_LUCK_FLEE;
	float ratio_enemy = ((static_cast<float>(entity->getHealth()) / entity->getMaxHealth()) * BASE_RATIO_ENEMY_HP_FLEE);
	float ratio_player = ((static_cast<float>(player->getHealth()) / player->getMaxHealth()) * BASE_RATIO_PLAYER_HP_FLEE);
	flee_base_chance += player_bonus_chance - ratio_enemy - ratio_player;

	// get the final percentage
	float final_chance = std::clamp(flee_base_chance, MIN_FLEE_CHANCE, MAX_FLEE_CHANCE);

	// roll the dice
	std::uniform_int_distribution<int> roll_100(0, 99);
	if (roll_100(_rng) < final_chance)
		return true;
	return false;
}


// REWARDS
const std::string	CombatManager::rewardsPlayer(Player *player, Enemy *enemy) {
	std::uniform_int_distribution<int> roll_base_money(10, 20);
	int money_earn = roll_base_money(_rng);

	// SPARED
	if (enemy->hasBeenSpared()) {
		std::uniform_int_distribution<int> roll_bonus_spared(5, 10);
		money_earn += roll_bonus_spared(_rng);
	}

	// ENEMY TYPE
	if (enemy->getType() == EnemyType::ENEMY) {
		std::uniform_int_distribution<int> roll_bonus_enemy_type(5, 10);
		money_earn += roll_bonus_enemy_type(_rng);
	}
	else if (enemy->getType() == EnemyType::BOSS) {
		std::uniform_int_distribution<int> roll_bonus_boss_type(11, 22);
		money_earn += roll_bonus_boss_type(_rng);
	}

	// HEALTH BONUS
	if (enemy->getMaxHealth() >= 200) {
		std::uniform_int_distribution<int> roll_bonus_enemy_hp(3, 9);
		money_earn += roll_bonus_enemy_hp(_rng);
	}

	player->setMoney(player->getMoney() + money_earn);

	return "You earn " + std::to_string(money_earn) + "$";
}


// HELPER
int					CombatManager::getRandomInt(int min, int max) {
	std::uniform_int_distribution<int> r(min, max);
	return r(_rng);
}


// ============================================================================
// =====================         PRIVATE      =================================
// ============================================================================

bool				CombatManager::setRandomSparedStatus(Entity *entity) {
	Enemy* enemy = dynamic_cast<Enemy*>(entity);
	if (!enemy)
		return false;

	if (enemy->hasBeenAttacked())
		return false;

	std::uniform_int_distribution<int> roll_100(0, 99);
	float spare_chance = 33;
	if (roll_100(_rng) >= spare_chance)
		return false;

	enemy->setCanBeSparedState(true);
	return true;

}


CombatBehavior&		CombatManager::getBehavior(EnemyBehavior behavior) const {
	auto it = _behaviors.find(behavior);
	if (it == _behaviors.end())
		it = _behaviors.find(EnemyBehavior::BASIC);

	return *it->second;
}

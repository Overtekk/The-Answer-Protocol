/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   queen_behavior.cpp                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 11:32:01 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/29 14:34:00 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <algorithm>
# include <chrono>
# include <memory>
# include <optional>
# include <tuple>
# include <string>
# include <vector>

# include "base_class/entities/Entity.hpp"
# include "base_class/entities/Enemy.hpp"
# include "base_class/entities/Player.hpp"
# include "core/CombatManager.hpp"
# include "core/CombatTypes.hpp"
# include "core/DialogueManager.hpp"
# include "core/custom_combat_behavior/QueenBehavior.hpp"
# include "core/custom_combat_behavior/SwatchlingsBehavior.hpp"
# include "core/custom_combat_behavior/GuardDogBehavior.hpp"
# include "core/custom_combat_behavior/KRoundBehavior.hpp"
# include "core/custom_combat_behavior/VirovirokunBehavior.hpp"
# include "core/custom_combat_behavior/KawKawBehavior.hpp"
# include "core/custom_combat_behavior/MausBehavior.hpp"
# include "config/Enums.hpp"
# include "config/config_messages.h"


# define NUMBER_OF_ATTACKS		7

# define HALF_HP_PERCENT		50
# define QUARTER_HP_PERCENT		25
# define BONUS_DAMAGE_PER_PHASE	3
# define DAMAGE_CAP_DIVIDER		4

# define ACID_COLUMNS			8
# define MIN_NUMBER_OF_BOTTLES	12
# define MAX_NUMBER_OF_BOTTLES	16
# define AIMED_BOTTLE_CHANCE	50
# define BOTTLES_PER_LEVEL		3
# define AIMED_CHANCE_PER_LEVEL	15
# define WARNING_LEVEL_SPEED_UP_IN_MS	75
# define FIRST_WARNING_IN_MS	1300
# define WARNING_SPEED_UP_IN_MS	60
# define FASTEST_WARNING_IN_MS	450
# define FIRST_SPAWN_IN_MS		900
# define SPAWN_SPEED_UP_IN_MS	40
# define FASTEST_SPAWN_IN_MS	300
# define FALLING_TIME_IN_MS		400
# define SPLASH_FRAMES			2
# define ACID_DAMAGE_DIVIDER	4


// ============================================================================
// =====================       CONSTRUCTOR      ===============================
// ============================================================================
QueenBehavior::QueenBehavior(DialogueManager& dialogue_manager, CombatManager& combat_manager):
	CombatBehavior(dialogue_manager, combat_manager),
	_bombs(std::make_unique<SwatchlingsBehavior>(dialogue_manager, combat_manager)),
	_bones(std::make_unique<GuardDogBehavior>(dialogue_manager, combat_manager)),
	_rolls(std::make_unique<KRoundBehavior>(dialogue_manager, combat_manager)),
	_syringe(std::make_unique<VirovirokunBehavior>(dialogue_manager, combat_manager)),
	_crow(std::make_unique<KawKawBehavior>(dialogue_manager, combat_manager)),
	_mice(std::make_unique<MausBehavior>(dialogue_manager, combat_manager)) {}


QueenBehavior::~QueenBehavior() = default;


// ============================================================================
// =====================         PUBLIC      ==================================
// ============================================================================
EnemyTurnResult				QueenBehavior::enemyTurn(Player* player, Entity* entity, CombatContext& context) {
	context.hard_mode = true;
	context.damage_cap = player->getMaxHealth() / DAMAGE_CAP_DIVIDER;

	// the less hp she has, the more she has fun (harder attacks and more damage)
	std::optional<std::string> phase_text = updatePhase(entity, context);
	EnemyTurnResult result = chooseAttack(player, entity, context);

	if (phase_text)
		result.messages.insert(result.messages.begin(), *phase_text);

	return result;
}


InputResult					QueenBehavior::resolveEnemyTurn(Player* player, Entity* entity, CombatContext& context, const std::optional<std::string>& input) {
	if (context.queen_attack == QueenAttack::ACID)
		return resolveAcid(player, entity, context);

	return getAttack(context)->resolveEnemyTurn(player, entity, context, input);
}


std::string					QueenBehavior::nextFrame(CombatContext& context) {
	if (context.queen_attack == QueenAttack::ACID)
		return nextAcidFrame(context);

	return getAttack(context)->nextFrame(context);
}


void						QueenBehavior::jump(CombatContext& context) {
	if (context.queen_attack != QueenAttack::ACID)
		getAttack(context)->jump(context);
}


void						QueenBehavior::move(CombatContext& context, Direction direction) {
	if (context.queen_attack != QueenAttack::ACID) {
		getAttack(context)->move(context, direction);
		return;
	}

	// only left and right under the bottles
	if (direction == Direction::WEST)
		context.acid_col = std::max(context.acid_col - 1, 0);
	else if (direction == Direction::EAST)
		context.acid_col = std::min(context.acid_col + 1, ACID_COLUMNS - 1);
}


bool						QueenBehavior::canFlee() const {
	return false;
}


bool						QueenBehavior::staysWhenDefeated() const {
	return true;
}


std::string					QueenBehavior::getPlayerLoseText(Enemy* enemy) const {
	return _dialogue_manager.getLine(enemy->getID(), "player_lose").value_or("");
}


// ============================================================================
// =====================         PRIVATE      =================================
// ============================================================================
// only "act check"
std::vector<std::string>	QueenBehavior::getActionNames() const {
	return {};
}


std::optional<ActReturn>	QueenBehavior::actSpecific(Enemy* enemy, CombatContext& context, const std::string& action) {
	std::ignore = enemy;
	std::ignore = context;
	std::ignore = action;

	return std::nullopt;
}


EnemyTurnResult				QueenBehavior::chooseAttack(Player* player, Entity* entity, CombatContext& context) {
	// a random attack, never the same two times in a row
	QueenAttack attack;
	do {
		attack = static_cast<QueenAttack>(_combat_manager.getRandomInt(0, NUMBER_OF_ATTACKS - 1));
	} while (attack == context.queen_attack);
	context.queen_attack = attack;

	if (attack == QueenAttack::ACID)
		return acidTurn(entity, context);

	return getAttack(context)->enemyTurn(player, entity, context);
}


// 50% hp, then 25% hp: harder attacks, more damage and a text the first time
std::optional<std::string>	QueenBehavior::updatePhase(Entity* entity, CombatContext& context) {
	int hp_percent = entity->getHealth() * 100 / std::max(1, entity->getMaxHealth());
	int phase = 0;

	if (hp_percent <= QUARTER_HP_PERCENT)
		phase = 2;
	else if (hp_percent <= HALF_HP_PERCENT)
		phase = 1;

	context.hard_level = phase;
	context.bonus_damage = phase * BONUS_DAMAGE_PER_PHASE;

	if (phase <= context.queen_phase)
		return std::nullopt;

	context.queen_phase = phase;
	return _dialogue_manager.getLine(entity->getID(), phase == 2 ? "quarter_hp" : "half_hp");
}


CombatBehavior*				QueenBehavior::getAttack(const CombatContext& context) const {
	switch (context.queen_attack) {
		case QueenAttack::BOMBS:	return _bombs.get();
		case QueenAttack::BONES:	return _bones.get();
		case QueenAttack::ROLLS:	return _rolls.get();
		case QueenAttack::SYRINGE:	return _syringe.get();
		case QueenAttack::CROW:		return _crow.get();
		case QueenAttack::MICE:		return _mice.get();
		default:					return _bones.get();
	}
}


// ========
// = ACID =
// ========
EnemyTurnResult				QueenBehavior::acidTurn(Entity* entity, CombatContext& context) {
	EnemyTurnResult result;

	context.acid_bottles.clear();
	context.acid_left = _combat_manager.getRandomInt(MIN_NUMBER_OF_BOTTLES, MAX_NUMBER_OF_BOTTLES) + context.hard_level * BOTTLES_PER_LEVEL;
	context.acid_count = context.acid_left;
	context.acid_spawned = 0;
	context.acid_hit = 0;
	context.acid_just_hit = false;
	context.acid_col = ACID_COLUMNS / 2;
	context.next_bottle = std::chrono::steady_clock::now();

	result.messages.push_back(entity->getName() + " throws acid bottles! Watch the ❗ and move with the arrows [LEFT] and [RIGHT]!");
	result.messages.push_back(COMBAT_MINIGAME_START);
	context.next_frame = std::chrono::steady_clock::now();

	return result;
}


InputResult					QueenBehavior::resolveAcid(Player* player, Entity* entity, CombatContext& context) {
	InputResult result;

	if (context.acid_hit == 0)
		result.messages.push_back("You dodged all the acid!");
	else
		result.messages.push_back("Acid bottles that hit you: " + std::to_string(context.acid_hit) + "/" + std::to_string(context.acid_count));

	int damage = context.acid_hit * std::max(1, entity->getAttackValue() / ACID_DAMAGE_DIVIDER);
	result.messages.push_back(_combat_manager.enemyDealDamage(player, entity, damage, context));

	return result;
}


std::string					QueenBehavior::nextAcidFrame(CombatContext& context) {
	const auto now = std::chrono::steady_clock::now();

	// remove the splashes that are over
	for (AcidBottle& bottle : context.acid_bottles) {
		if (bottle.landed)
			bottle.splash_frames--;
	}
	context.acid_bottles.erase(
		std::remove_if(context.acid_bottles.begin(), context.acid_bottles.end(), [](const AcidBottle& bottle) { return bottle.landed && bottle.splash_frames <= 0; }),
		context.acid_bottles.end());

	if (context.acid_left > 0 && now >= context.next_bottle)
		spawnBottle(context);

	// the bottles touch the ground
	context.acid_just_hit = false;
	for (AcidBottle& bottle : context.acid_bottles) {
		if (bottle.landed || now < bottle.land_time)
			continue;

		bottle.landed = true;
		bottle.splash_frames = SPLASH_FRAMES;

		if (bottle.col == context.acid_col) {
			context.acid_hit++;
			context.acid_just_hit = true;
		}
	}

	std::string frame = drawAcid(context);

	if (context.acid_left <= 0 && context.acid_bottles.empty())
		context.next_frame.reset();

	return frame;
}


// each bottle falls faster than the previous one
void						QueenBehavior::spawnBottle(CombatContext& context) {
	AcidBottle bottle;
	const auto now = std::chrono::steady_clock::now();

	if (_combat_manager.getRandomInt(1, 100) <= AIMED_BOTTLE_CHANCE + context.hard_level * AIMED_CHANCE_PER_LEVEL)
		bottle.col = context.acid_col;
	else
		bottle.col = _combat_manager.getRandomInt(0, ACID_COLUMNS - 1);

	int fastest_warning = FASTEST_WARNING_IN_MS - context.hard_level * WARNING_LEVEL_SPEED_UP_IN_MS;
	int warning = std::max(FIRST_WARNING_IN_MS - context.acid_spawned * WARNING_SPEED_UP_IN_MS, fastest_warning);
	int spawn = std::max(FIRST_SPAWN_IN_MS - context.acid_spawned * SPAWN_SPEED_UP_IN_MS, FASTEST_SPAWN_IN_MS);

	bottle.land_time = now + std::chrono::milliseconds(warning);
	context.next_bottle = now + std::chrono::milliseconds(spawn);
	context.acid_bottles.push_back(bottle);
	context.acid_spawned++;
	context.acid_left--;
}


// two lines: the bottles in the sky, then the player on the ground
std::string					QueenBehavior::drawAcid(const CombatContext& context) const {
	const auto falling_time = std::chrono::steady_clock::now() + std::chrono::milliseconds(FALLING_TIME_IN_MS);
	std::string sky = "";
	std::string ground = "";

	for (int col = 0; col < ACID_COLUMNS; col++) {
		bool warning = false;
		bool falling = false;
		bool splash = false;

		for (const AcidBottle& bottle : context.acid_bottles) {
			if (bottle.col != col)
				continue;

			if (bottle.landed)
				splash = true;
			else if (bottle.land_time <= falling_time)
				falling = true;
			else
				warning = true;
		}

		if (falling)
			sky += "🧪";
		else if (warning)
			sky += "❗";
		else
			sky += "⬛";

		if (col == context.acid_col)
			ground += context.acid_just_hit ? "💔" : "💗";
		else if (splash)
			ground += "💥";
		else
			ground += "⬛";
	}

	return "[ " + sky + GRID_ROW_SEPARATOR + ground + " ]";
}

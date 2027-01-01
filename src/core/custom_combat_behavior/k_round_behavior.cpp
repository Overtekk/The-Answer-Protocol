/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   k_round_behavior.cpp                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 10:11:52 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/29 14:34:00 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <algorithm>
# include <cstdlib>
# include <chrono>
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
# include "core/custom_combat_behavior/KRoundBehavior.hpp"
# include "config/config_messages.h"


# define BOWS_TO_FALL			8
# define BOWS_PER_CHECK_TEXT	1
# define HARD_LEVEL				8
# define HARD_LEVEL_STEP			2
# define BONUS_DAMAGE_PER_LEVEL	1

# define NUMBER_OF_ATTACKS		4

# define TRACK_WIDTH			14
# define JUMP_FRAME				2
# define LANDING_FRAMES			2
# define DAMAGE_DIVIDER			3

# define MIN_NUMBER_OF_ROLLS	4
# define MIN_ROLLS_SPACE		5
# define MAX_ROLLS_SPACE		8
# define FAST_ROLL_CHANCE		20
# define FAST_CHANCE_PER_LEVEL	5
# define BOUNCE_CHANCE			40

# define NUMBER_OF_LANES		3
# define MIN_NUMBER_OF_WALLS	5
# define MIN_WALLS_SPACE		4
# define MAX_WALLS_SPACE		7
# define DOUBLE_WALL_CHANCE		25
# define DOUBLE_CHANCE_PER_LEVEL	8

# define MIN_NUMBER_OF_BOOMERANGS	2
# define MIN_BOOMERANG_TURN		3
# define MAX_BOOMERANG_TURN		6
# define BOOMERANG_BACK_CELLS	6

# define KNIGHTS_GRID_SIZE		5
# define MIN_KNIGHTS_WAVES		3
# define MIN_KNIGHTS			1
# define MAX_KNIGHTS			3
# define MAX_SAFE_DISTANCE		2
# define MAX_KNIGHTS_TRIES		50
# define FIRST_STRIKE_IN_MS		1800
# define STRIKE_LEVEL_SPEED_UP_IN_MS	50
# define STRIKE_WAVE_SPEED_UP_IN_MS	100
# define FASTEST_STRIKE_IN_MS	800
# define STRIKE_FRAMES			2

# define ACT_BOW	"bow"


// ============================================================================
// =====================       CONSTRUCTOR      ===============================
// ============================================================================
KRoundBehavior::KRoundBehavior(DialogueManager& dialogue_manager, CombatManager& combat_manager):
	CombatBehavior(dialogue_manager, combat_manager) {}


// ============================================================================
// =====================         PUBLIC      ==================================
// ============================================================================
EnemyTurnResult				KRoundBehavior::enemyTurn(Player* player, Entity* entity, CombatContext& context) {
	std::ignore = player;

	EnemyTurnResult result;

	context.rolls.clear();
	context.knights.clear();
	context.round_hits = 0;
	context.round_jump_tick = 0;
	context.round_just_hit = false;

	// each bow makes him hit harder (the queen has her own bonus)
	if (!context.hard_mode)
		context.bonus_damage = getLevel(context) * BONUS_DAMAGE_PER_LEVEL;

	// a random attack, never the same two times in a row
	KRoundAttack attack;
	do {
		attack = static_cast<KRoundAttack>(_combat_manager.getRandomInt(0, NUMBER_OF_ATTACKS - 1));
	} while (attack == context.round_attack);
	context.round_attack = attack;

	switch (attack) {
		case KRoundAttack::LANES:
			initLanes(context);
			result.messages.push_back(entity->getName() + " rolls on the 3 lanes! Use the arrows [UP] and [DOWN] to go on a free lane!");
			break;
		case KRoundAttack::KNIGHTS:
			initKnights(context);
			result.messages.push_back(entity->getName() + " calls the knights! Use the arrows to leave the 🐴 and the ❗ cells before they strike!");
			break;
		case KRoundAttack::BOOMERANG:
			initBoomerang(context);
			result.messages.push_back(entity->getName() + " rolls back and forth! 👑 coming: press [SPACE] to jump over. 💨 going away: wait for him to come back!");
			break;
		default:
			initRoll(context);
			result.messages.push_back(entity->getName() + " rolls at you! 👑 rolling: press [SPACE] to jump over. 💫 bouncing: stay on the ground!");
			break;
	}

	result.messages.push_back(COMBAT_MINIGAME_START);
	context.next_frame = std::chrono::steady_clock::now();

	return result;
}


InputResult					KRoundBehavior::resolveEnemyTurn(Player* player, Entity *entity, CombatContext &context, const std::optional<std::string> &input) {
	std::ignore = input;

	InputResult result;

	if (context.round_hits == 0)
		result.messages.push_back("You dodged " + entity->getName() + "!");
	else if (context.round_attack == KRoundAttack::KNIGHTS)
		result.messages.push_back("The knights hit you " + std::to_string(context.round_hits) + " time(s).");
	else
		result.messages.push_back(entity->getName() + " rolled over you " + std::to_string(context.round_hits) + " time(s).");

	int damage = context.round_hits * std::max(1, entity->getAttackValue() / DAMAGE_DIVIDER);
	result.messages.push_back(_combat_manager.enemyDealDamage(player, entity, damage, context));

	return result;
}


std::string					KRoundBehavior::nextFrame(CombatContext &context) {
	if (context.round_attack == KRoundAttack::KNIGHTS)
		return nextKnightsFrame(context);

	if (context.round_attack == KRoundAttack::LANES)
		return nextLanesFrame(context);

	return nextTrackFrame(context);
}


void						KRoundBehavior::jump(CombatContext &context) {
	if (context.round_attack != KRoundAttack::ROLL && context.round_attack != KRoundAttack::BOOMERANG)
		return;

	if (context.round_jump_tick == 0)
		context.round_jump_tick = JUMP_FRAME + LANDING_FRAMES;
}


void						KRoundBehavior::move(CombatContext &context, Direction direction) {
	if (context.round_attack == KRoundAttack::LANES) {
		if (direction == Direction::NORTH)
			context.round_row = std::max(context.round_row - 1, 0);
		else if (direction == Direction::SOUTH)
			context.round_row = std::min(context.round_row + 1, NUMBER_OF_LANES - 1);
		return;
	}

	if (context.round_attack != KRoundAttack::KNIGHTS)
		return;

	switch (direction) {
		case Direction::NORTH:	context.round_row--;	break;
		case Direction::SOUTH:	context.round_row++;	break;
		case Direction::WEST:	context.round_col--;	break;
		case Direction::EAST:	context.round_col++;	break;
		default:				return;
	}

	// stay in the grid
	context.round_row = std::clamp(context.round_row, 0, KNIGHTS_GRID_SIZE - 1);
	context.round_col = std::clamp(context.round_col, 0, KNIGHTS_GRID_SIZE - 1);
}


// once spared, he always says his last line
std::optional<std::string>	KRoundBehavior::getSparedTalk(Enemy* enemy) const {
	const std::vector<DialogueStage>& stages = _dialogue_manager.getStages(enemy->getID());
	if (stages.empty())
		return std::nullopt;

	return _dialogue_manager.getLine(enemy->getID(), "talk_" + std::to_string(stages.back().last_stage));
}


// ============================================================================
// =====================         PRIVATE      =================================
// ============================================================================
std::vector<std::string>	KRoundBehavior::getActionNames() const {
	return {ACT_BOW};
}


// each bow loosens the crown and makes K.Round angrier (harder attacks)
std::optional<ActReturn>	KRoundBehavior::actSpecific(Enemy* enemy, CombatContext& context, const std::string& action) {
	ActReturn result;

	// not the good action
	if (action != ACT_BOW)
		return std::nullopt;

	context.crown_bows++;
	result.message = _dialogue_manager.getLine(enemy->getID(), "act_bow").value_or("You bowed.");
	result.message += " " + _dialogue_manager.getLine(enemy->getID(), "act_bow_result").value_or("");
	result.message += " " + _dialogue_manager.getLine(enemy->getID(), "check_bow_" + std::to_string(getCheckStage(context))).value_or("");

	// the crown falls: the combat is over
	if (context.crown_bows >= BOWS_TO_FALL) {
		enemy->setCanBeSparedState(true);
		result.message += " " + _dialogue_manager.getLine(enemy->getID(), "spare").value_or("");
		result.end_combat = true;
		result.next_turn = false;
	}

	return result;
}


const std::string			KRoundBehavior::getCheckStatus(Enemy* enemy, const CombatContext& context) const {
	std::string result;

	result = enemy->getName() + ": HP: " + std::to_string(enemy->getHealth()) + " | Attack: " + std::to_string(enemy->getAttackValue()) + " | ";

	if (enemy->getMaxHealth() / 3 > enemy->getHealth())
		result += _dialogue_manager.getLowHPText(enemy->getID());

	else if (context.crown_bows > 0)
		result += _dialogue_manager.getLine(enemy->getID(), "check_bow_" + std::to_string(getCheckStage(context))).value_or("");

	else
		result += _dialogue_manager.getCheckDialogue(enemy->getID());

	return result;
}


// the queen always uses the hardest attacks, even harder with her low hp
int							KRoundBehavior::getLevel(const CombatContext &context) const {
	if (context.hard_mode)
		return HARD_LEVEL + context.hard_level * HARD_LEVEL_STEP;

	return context.crown_bows;
}


// there are less texts than bows: one text for each 2 bows
int							KRoundBehavior::getCheckStage(const CombatContext &context) const {
	return (context.crown_bows + BOWS_PER_CHECK_TEXT - 1) / BOWS_PER_CHECK_TEXT;
}


// =========
// = TRACK =
// =========
// the rolls reach the player one after the other, a fast roll starts further
void						KRoundBehavior::initRoll(CombatContext &context) {
	int level = getLevel(context);
	int count = MIN_NUMBER_OF_ROLLS + level / 2;
	int fast_chance = FAST_ROLL_CHANCE + level * FAST_CHANCE_PER_LEVEL;
	int max_space = std::max(MIN_ROLLS_SPACE, MAX_ROLLS_SPACE - level / 3);

	int arrival_frame = TRACK_WIDTH - 1;
	for (int i = 0; i < count; i++) {
		Roll roll;
		roll.kind = _combat_manager.getRandomInt(1, 100) <= BOUNCE_CHANCE ? RollKind::BOUNCE : RollKind::ROLL;
		roll.speed = _combat_manager.getRandomInt(1, 100) <= fast_chance ? 2 : 1;
		roll.pos = arrival_frame * roll.speed;
		context.rolls.push_back(roll);
		arrival_frame += _combat_manager.getRandomInt(MIN_ROLLS_SPACE, max_space);
	}
}


// K.Round passes the player, turns back behind him and comes back
void						KRoundBehavior::initBoomerang(CombatContext &context) {
	int level = getLevel(context);
	int count = MIN_NUMBER_OF_BOOMERANGS + level / 3;
	int max_turn = std::max(MIN_BOOMERANG_TURN, MAX_BOOMERANG_TURN - level / 3);

	int arrival_frame = TRACK_WIDTH - 1;
	for (int i = 0; i < count; i++) {
		Roll roll;
		roll.kind = RollKind::BOOMERANG;
		roll.pos = arrival_frame;
		roll.turn_pos = -_combat_manager.getRandomInt(MIN_BOOMERANG_TURN, max_turn);
		context.rolls.push_back(roll);

		// next one after his come back
		arrival_frame += -2 * roll.turn_pos + _combat_manager.getRandomInt(MIN_ROLLS_SPACE, MAX_ROLLS_SPACE);
	}
}


std::string					KRoundBehavior::nextTrackFrame(CombatContext &context) {
	context.round_just_hit = false;
	bool in_the_air = context.round_jump_tick > LANDING_FRAMES;

	for (Roll& roll : context.rolls) {
		roll.pos += roll.dir * roll.speed;

		if (roll.kind == RollKind::BOOMERANG && roll.dir < 0 && roll.pos <= roll.turn_pos)
			roll.dir = 1;

		// only a bouncing K.Round hits in the air
		if (roll.pos == 0 && (roll.kind == RollKind::BOUNCE) == in_the_air) {
			context.round_hits++;
			context.round_just_hit = true;
		}
	}

	context.rolls.erase(
		std::remove_if(context.rolls.begin(), context.rolls.end(), [](const Roll& roll) {
			if (roll.dir > 0)
				return roll.pos >= TRACK_WIDTH;
			return roll.pos < 0 && roll.kind != RollKind::BOOMERANG;
		}),
		context.rolls.end());

	if (context.rolls.empty())
		context.next_frame.reset();

	std::string track = drawTrack(context);

	if (context.round_jump_tick > 0)
		context.round_jump_tick--;

	return track;
}


std::string					KRoundBehavior::drawTrack(const CombatContext &context) const {
	std::string track = "[ ";

	// the boomerang comes back from behind the player
	int first_cell = context.round_attack == KRoundAttack::BOOMERANG ? -BOOMERANG_BACK_CELLS : 0;

	for (int i = first_cell; i < TRACK_WIDTH; i++) {
		const auto roll = std::find_if(context.rolls.begin(), context.rolls.end(), [i](const Roll& r) { return r.pos == i; });

		if (i == 0) {
			if (context.round_just_hit)
				track += "💔";
			else if (context.round_jump_tick > LANDING_FRAMES)
				track += "🔺";
			else
				track += "❤️";
		}
		else if (roll != context.rolls.end()) {
			if (roll->kind == RollKind::BOUNCE)
				track += "💫";
			else if (roll->kind == RollKind::BOOMERANG && (roll->pos > 0) == (roll->dir > 0))
				track += "💨";
			else
				track += "👑";
		}
		else
			track += "▪️";

		track += " ";
	}

	return track += "]";
}


// =========
// = LANES =
// =========
// walls of K.Round on 1 or 2 lanes, there is always a free lane
void						KRoundBehavior::initLanes(CombatContext &context) {
	int level = getLevel(context);
	int count = MIN_NUMBER_OF_WALLS + level;
	int double_chance = DOUBLE_WALL_CHANCE + level * DOUBLE_CHANCE_PER_LEVEL;
	int max_space = std::max(MIN_WALLS_SPACE, MAX_WALLS_SPACE - level / 2);

	context.round_row = NUMBER_OF_LANES / 2;

	int arrival_frame = TRACK_WIDTH - 1;
	for (int i = 0; i < count; i++) {
		int free_lane = _combat_manager.getRandomInt(0, NUMBER_OF_LANES - 1);
		bool double_wall = _combat_manager.getRandomInt(1, 100) <= double_chance;
		int single_lane = _combat_manager.getRandomInt(0, NUMBER_OF_LANES - 1);

		for (int lane = 0; lane < NUMBER_OF_LANES; lane++) {
			if (lane == free_lane || (!double_wall && lane != single_lane))
				continue;

			Roll roll;
			roll.pos = arrival_frame;
			roll.lane = lane;
			context.rolls.push_back(roll);
		}

		arrival_frame += _combat_manager.getRandomInt(MIN_WALLS_SPACE, max_space);
	}
}


std::string					KRoundBehavior::nextLanesFrame(CombatContext &context) {
	context.round_just_hit = false;

	for (Roll& roll : context.rolls) {
		roll.pos -= roll.speed;

		if (roll.pos == 0 && roll.lane == context.round_row) {
			context.round_hits++;
			context.round_just_hit = true;
		}
	}

	context.rolls.erase(
		std::remove_if(context.rolls.begin(), context.rolls.end(), [](const Roll& roll) { return roll.pos < 0; }),
		context.rolls.end());

	if (context.rolls.empty())
		context.next_frame.reset();

	return drawLanes(context);
}


std::string					KRoundBehavior::drawLanes(const CombatContext &context) const {
	std::string lanes = "[ ";

	for (int lane = 0; lane < NUMBER_OF_LANES; lane++) {
		if (lane > 0)
			lanes += GRID_ROW_SEPARATOR;

		for (int i = 0; i < TRACK_WIDTH; i++) {
			const auto roll = std::find_if(context.rolls.begin(), context.rolls.end(), [i, lane](const Roll& r) { return r.pos == i && r.lane == lane; });

			if (i == 0 && lane == context.round_row)
				lanes += context.round_just_hit ? "💔" : "💗";
			else if (roll != context.rolls.end())
				lanes += "👑";
			else
				lanes += "⬛";
		}
	}

	return lanes + " ]";
}


// ===========
// = KNIGHTS =
// ===========
void						KRoundBehavior::initKnights(CombatContext &context) {
	context.knights_waves_left = MIN_KNIGHTS_WAVES + getLevel(context) / 2;
	context.knights_wave = 0;
	context.knights_strike_frames = 0;
	context.round_row = KNIGHTS_GRID_SIZE / 2;
	context.round_col = KNIGHTS_GRID_SIZE / 2;
}


// the first knight always targets the player, a safe cell is always close
void						KRoundBehavior::spawnKnights(CombatContext &context) {
	static const int l_moves[8][2] = { {1, 2}, {2, 1}, {-1, 2}, {-2, 1}, {1, -2}, {2, -1}, {-1, -2}, {-2, -1} };
	int level = getLevel(context);
	int max_knights = std::min(MAX_KNIGHTS, MIN_KNIGHTS + level / 3);

	for (int tries = 0; tries < MAX_KNIGHTS_TRIES; tries++) {
		context.knights.clear();
		int count = _combat_manager.getRandomInt(MIN_KNIGHTS, max_knights);

		while (static_cast<int>(context.knights.size()) < count) {
			Knight knight;

			if (context.knights.empty()) {
				const int* l_move = l_moves[_combat_manager.getRandomInt(0, 7)];
				knight.row = context.round_row + l_move[0];
				knight.col = context.round_col + l_move[1];
				if (knight.row < 0 || knight.row >= KNIGHTS_GRID_SIZE || knight.col < 0 || knight.col >= KNIGHTS_GRID_SIZE)
					continue;
			}
			else {
				knight.row = _combat_manager.getRandomInt(0, KNIGHTS_GRID_SIZE - 1);
				knight.col = _combat_manager.getRandomInt(0, KNIGHTS_GRID_SIZE - 1);
				if (knight.row == context.round_row && knight.col == context.round_col)
					continue;
			}
			context.knights.push_back(knight);
		}

		if (hasSafeCell(context))
			break;
	}

	int time_left = FIRST_STRIKE_IN_MS - level * STRIKE_LEVEL_SPEED_UP_IN_MS - context.knights_wave * STRIKE_WAVE_SPEED_UP_IN_MS;
	time_left = std::max(time_left, FASTEST_STRIKE_IN_MS);

	context.knights_strike_time = std::chrono::steady_clock::now() + std::chrono::milliseconds(time_left);
	context.knights_wave++;
	context.knights_waves_left--;
}


bool						KRoundBehavior::isAttacked(const CombatContext &context, int row, int col) const {
	for (const Knight& knight : context.knights) {
		int row_distance = std::abs(knight.row - row);
		int col_distance = std::abs(knight.col - col);

		if ((row_distance == 0 && col_distance == 0)
			|| (row_distance == 1 && col_distance == 2)
			|| (row_distance == 2 && col_distance == 1))
			return true;
	}
	return false;
}


bool						KRoundBehavior::hasSafeCell(const CombatContext &context) const {
	for (int row = 0; row < KNIGHTS_GRID_SIZE; row++) {
		for (int col = 0; col < KNIGHTS_GRID_SIZE; col++) {
			int distance = std::abs(row - context.round_row) + std::abs(col - context.round_col);
			if (distance <= MAX_SAFE_DISTANCE && !isAttacked(context, row, col))
				return true;
		}
	}
	return false;
}


std::string					KRoundBehavior::nextKnightsFrame(CombatContext &context) {
	context.round_just_hit = false;

	// the strike is over: next wave (the first one comes with the first frame)
	if (context.knights_strike_frames > 0) {
		context.knights_strike_frames--;
		if (context.knights_strike_frames == 0)
			context.knights.clear();
	}

	else if (context.knights.empty() && context.knights_waves_left > 0)
		spawnKnights(context);

	// the knights strike
	else if (!context.knights.empty() && std::chrono::steady_clock::now() >= context.knights_strike_time) {
		context.knights_strike_frames = STRIKE_FRAMES;
		if (isAttacked(context, context.round_row, context.round_col)) {
			context.round_hits++;
			context.round_just_hit = true;
		}
	}

	std::string grid = drawKnights(context);

	if (context.knights.empty() && context.knights_waves_left <= 0)
		context.next_frame.reset();

	return grid;
}


std::string					KRoundBehavior::drawKnights(const CombatContext &context) const {
	std::string grid = "[ ";

	for (int row = 0; row < KNIGHTS_GRID_SIZE; row++) {
		if (row > 0)
			grid += GRID_ROW_SEPARATOR;

		for (int col = 0; col < KNIGHTS_GRID_SIZE; col++) {
			const auto knight = std::find_if(context.knights.begin(), context.knights.end(), [row, col](const Knight& k) { return k.row == row && k.col == col; });

			if (row == context.round_row && col == context.round_col)
				grid += context.round_just_hit ? "💔" : "💗";
			else if (knight != context.knights.end())
				grid += "🐴";
			else if (isAttacked(context, row, col))
				grid += context.knights_strike_frames > 0 ? "💥" : "❗";
			else
				grid += "⬛";
		}
	}

	return grid + " ]";
}

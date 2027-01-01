/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swatchlings_behavior.cpp                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 14:21:05 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/29 14:34:00 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <algorithm>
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
# include "core/custom_combat_behavior/SwatchlingsBehavior.hpp"
# include "config/Enums.hpp"
# include "config/config_messages.h"


# define NUMBER_OF_SWATCHLINGS	3
# define NUMBER_OF_TALK_LINES	3

# define GRID_SIZE				8
# define MIN_NUMBER_OF_BOMBS	3
# define MAX_NUMBER_OF_BOMBS	7
# define MIN_BOMBS_BY_WAVE		1
# define MAX_BOMBS_BY_WAVE		3
# define EXPLOSION_FRAMES		2

// time before the explosion
# define MIN_BOMB_TIME_IN_MS		2000
# define MAX_BOMB_TIME_IN_MS		2600
# define WAVE_SPEED_UP_IN_MS		150
# define FASTEST_BOMB_TIME_IN_MS	1500
# define BOMB_WARNING_IN_MS			700
# define HARD_SPEED_UP_IN_MS		300
# define HARD_BOMBS_PER_LEVEL		2

# define TIME_AFTER_ACT_IN_SEC	2

# define ACT_CHECK	"check"
# define ACT_COLD	"cold"
# define ACT_WARM	"warm"


namespace {
	// name of the color, used to find the good "act_check_outfit_" dialogue
	std::string	color_to_string(OutfitColor color) {
		switch (color) {
			case OutfitColor::BLUE:		return "blue";
			case OutfitColor::GREEN:	return "green";
			case OutfitColor::YELLOW:	return "yellow";
			case OutfitColor::ORANGE:	return "orange";
			case OutfitColor::RED:		return "red";
		}
		return "nothing";
	}

	std::string	color_to_emoji(OutfitColor color) {
		switch (color) {
			case OutfitColor::BLUE:		return "🟦";
			case OutfitColor::GREEN:	return "🟩";
			case OutfitColor::YELLOW:	return "🟨";
			case OutfitColor::ORANGE:	return "🟧";
			case OutfitColor::RED:		return "🟥";
		}
		return "";
	}
}


// ============================================================================
// =====================       CONSTRUCTOR      ===============================
// ============================================================================
SwatchlingsBehavior::SwatchlingsBehavior(DialogueManager& dialogue_manager, CombatManager& combat_manager):
	CombatBehavior(dialogue_manager, combat_manager) {}


// ============================================================================
// =====================         PUBLIC      ==================================
// ============================================================================
// show the colors before the first turn: " Their outfits: 1) blue  2) red  3) yellow"
std::string					SwatchlingsBehavior::getStartText(CombatContext& context) {
	initOutfits(context);

	std::string text = " Their outfits:";
	for (int i = 0; i < NUMBER_OF_SWATCHLINGS; i++)
		text += "  " + std::to_string(i + 1) + ") " + color_to_emoji(context.outfits[i]) + " " + color_to_string(context.outfits[i]);

	return text;
}


EnemyTurnResult				SwatchlingsBehavior::enemyTurn(Player* player, Entity* entity, CombatContext& context) {
	std::ignore = player;
	std::ignore = entity;

	EnemyTurnResult result;

	initOutfits(context);

	// the more the colors are different, the more there are bombs
	context.bombs.clear();
	context.bombs_left = MIN_NUMBER_OF_BOMBS + getColorsDistance(context);
	if (context.hard_mode)
		context.bombs_left = MAX_NUMBER_OF_BOMBS + context.hard_level * HARD_BOMBS_PER_LEVEL;
	context.bomb_wave = 0;
	context.bombs_hit = 0;
	context.just_hit = false;
	context.player_row = GRID_SIZE / 2;
	context.player_col = GRID_SIZE / 2;

	result.messages.push_back(std::to_string(context.bombs_left) + " bombs are coming! Use the arrows to leave their row and their column!");
	result.messages.push_back(COMBAT_MINIGAME_START);
	context.next_frame = std::chrono::steady_clock::now();

	return result;
}


InputResult					SwatchlingsBehavior::resolveEnemyTurn(Player* player, Entity *entity, CombatContext &context, const std::optional<std::string> &input) {
	std::ignore = input;

	InputResult result;

	if (context.bombs_hit == 0)
		result.messages.push_back("You dodged all the bombs!");
	else
		result.messages.push_back("Bombs that hit you: " + std::to_string(context.bombs_hit));

	int damage = context.bombs_hit * entity->getAttackValue();
	result.messages.push_back(_combat_manager.enemyDealDamage(player, entity, damage, context));

	return result;
}


std::string					SwatchlingsBehavior::nextFrame(CombatContext& context) {
	const auto now = std::chrono::steady_clock::now();

	// remove the explosions that are over
	for (Bomb& bomb : context.bombs) {
		if (bomb.exploded)
			bomb.explosion_frames--;
	}
	context.bombs.erase(
		std::remove_if(context.bombs.begin(), context.bombs.end(), [](const Bomb& bomb) { return bomb.exploded && bomb.explosion_frames <= 0; }),
		context.bombs.end());

	// the first wave appears at the start of the attack
	bool next_wave = context.bomb_wave == 0;

	// BOOM
	for (Bomb& bomb : context.bombs) {
		if (bomb.exploded || now < bomb.explode_time)
			continue;

		explodeBomb(context, bomb);

		// first explosion of the last wave: the next one appears
		if (bomb.wave == context.bomb_wave)
			next_wave = true;
	}

	if (next_wave)
		spawnWave(context);

	std::string frame = drawGrid(context);
	context.just_hit = false;

	// end of the attack
	if (context.bombs.empty() && context.bombs_left <= 0)
		context.next_frame.reset();

	return frame;
}


void						SwatchlingsBehavior::move(CombatContext& context, Direction direction) {
	switch (direction) {
		case Direction::NORTH:	context.player_row--;	break;
		case Direction::SOUTH:	context.player_row++;	break;
		case Direction::WEST:	context.player_col--;	break;
		case Direction::EAST:	context.player_col++;	break;
		default:				return;
	}

	// stay in the grid
	context.player_row = std::clamp(context.player_row, 0, GRID_SIZE - 1);
	context.player_col = std::clamp(context.player_col, 0, GRID_SIZE - 1);
}


// ============================================================================
// =====================         PRIVATE      =================================
// ============================================================================
// only "act check [index]" exists for this enemy
bool						SwatchlingsBehavior::hasDefaultCheck() const {
	return false;
}


std::vector<std::string>	SwatchlingsBehavior::getActionNames() const {
	return {ACT_CHECK " [1-3]", ACT_COLD " [1-3]", ACT_WARM " [1-3]"};
}


std::optional<ActReturn>	SwatchlingsBehavior::actSpecific(Enemy* enemy, CombatContext& context, const std::string& action) {
	ActReturn result;

	initOutfits(context);

	// "cold 2" -> name = "cold" and index = "2"
	std::string name = action;
	std::string index = "";

	size_t space = action.find(' ');
	if (space != std::string::npos) {
		name = action.substr(0, space);
		index = action.substr(action.find_last_of(' ') + 1);
	}

	// not the good action
	if (name != ACT_CHECK && name != ACT_COLD && name != ACT_WARM)
		return std::nullopt;

	// all the outfits are the same, so no need to change them
	if (name != ACT_CHECK && enemy->getCanBeSparedState()) {
		result.message = _dialogue_manager.getCanSpareText(enemy->getID());
		result.next_turn = false;
		return result;
	}

	// the player choose which swatchling he wants
	for (int i = 0; i < NUMBER_OF_SWATCHLINGS; i++) {
		if (index != std::to_string(i + 1))
			continue;

		if (name == ACT_CHECK)
			return checkOutfit(enemy, context, i);

		return changeOutfit(enemy, context, i, name == ACT_WARM);
	}

	// no index or bad index
	result.message = "Which Swatchling? Use \"act " + name + " [index]\" with an index from 1 to " + std::to_string(NUMBER_OF_SWATCHLINGS) + ".";
	result.next_turn = false;
	return result;
}


// ==========
// = OUTFIT =
// ==========
// one cold color, one neutral and one warm, in a random order. Does nothing if they are already choosen
void						SwatchlingsBehavior::initOutfits(CombatContext& context) const {
	if (!context.outfits.empty())
		return;

	context.outfits.push_back(_combat_manager.getRandomInt(0, 1) == 0 ? OutfitColor::BLUE : OutfitColor::GREEN);
	context.outfits.push_back(OutfitColor::YELLOW);
	context.outfits.push_back(_combat_manager.getRandomInt(0, 1) == 0 ? OutfitColor::ORANGE : OutfitColor::RED);

	// shuffle
	for (int i = NUMBER_OF_SWATCHLINGS - 1; i > 0; i--)
		std::swap(context.outfits[i], context.outfits[_combat_manager.getRandomInt(0, i)]);
}


// distance between the coldest and the warmest: 0 (all the same) to 4 (blue and red)
int							SwatchlingsBehavior::getColorsDistance(const CombatContext& context) const {
	const auto [coldest, warmest] = std::minmax_element(context.outfits.begin(), context.outfits.end());

	return static_cast<int>(*warmest) - static_cast<int>(*coldest);
}


ActReturn					SwatchlingsBehavior::checkOutfit(Enemy* enemy, const CombatContext& context, int index) const {
	ActReturn result;

	std::string color = color_to_string(context.outfits[index]);
	result.message = _dialogue_manager.getLine(enemy->getID(), "act_check_outfit_" + color).value_or("Swatchling's outfit is " + color + ".");
	result.extra_delay = std::chrono::seconds(TIME_AFTER_ACT_IN_SEC);

	return result;
}


ActReturn					SwatchlingsBehavior::changeOutfit(Enemy* enemy, CombatContext& context, int index, bool warm) const {
	ActReturn result;

	// random talk
	std::string talk_key = warm ? "act_warmify_" : "act_coldify_";
	talk_key += std::to_string(_combat_manager.getRandomInt(1, NUMBER_OF_TALK_LINES));
	result.message = _dialogue_manager.getLine(enemy->getID(), talk_key).value_or("You talked about the weather.") + " ";

	OutfitColor& outfit = context.outfits[index];

	// already at the limit, the player doesn't lose his turn
	if (outfit == (warm ? OutfitColor::RED : OutfitColor::BLUE)) {
		result.message += _dialogue_manager.getLine(enemy->getID(), "act_check_outfit_nothing").value_or(defaultActMessage);
		result.next_turn = false;
		return result;
	}

	// the colors are sorted in the enum: +1 is warmer, -1 is colder
	outfit = static_cast<OutfitColor>(static_cast<int>(outfit) + (warm ? 1 : -1));
	result.message += _dialogue_manager.getLine(enemy->getID(), warm ? "act_warm_result" : "act_cold_result").value_or("Swatchling's color changed.");
	result.extra_delay = std::chrono::seconds(TIME_AFTER_ACT_IN_SEC);

	// all the same color
	if (getColorsDistance(context) == 0) {
		enemy->setCanBeSparedState(true);
		result.message += " " + _dialogue_manager.getCanSpareText(enemy->getID());
	}

	return result;
}


// ==========
// = ATTACK =
// ==========
// 1 to 3 bombs appear at the same time, if there are enough left
void						SwatchlingsBehavior::spawnWave(CombatContext& context) const {
	if (context.bombs_left <= 0)
		return;

	int number = std::min(_combat_manager.getRandomInt(MIN_BOMBS_BY_WAVE, MAX_BOMBS_BY_WAVE), context.bombs_left);

	context.bomb_wave++;
	context.bombs_left -= number;

	// the first bomb of the wave aims the player, so he can't stay at the same place
	for (int i = 0; i < number; i++)
		spawnBomb(context, i == 0);
}


void						SwatchlingsBehavior::spawnBomb(CombatContext& context, bool aim_player) const {
	Bomb bomb;
	bomb.wave = context.bomb_wave;
	bool already_used;
	bool same_row = _combat_manager.getRandomInt(0, 1) == 0;

	// find a cell without a bomb and without the player (he would hide it)
	do {
		bomb.row = _combat_manager.getRandomInt(0, GRID_SIZE - 1);
		bomb.col = _combat_manager.getRandomInt(0, GRID_SIZE - 1);

		// put it on the row or on the column of the player
		if (aim_player && same_row)
			bomb.row = context.player_row;
		else if (aim_player)
			bomb.col = context.player_col;

		already_used = std::any_of(context.bombs.begin(), context.bombs.end(), [&bomb](const Bomb& other) { return other.row == bomb.row && other.col == bomb.col; });
	} while (already_used || (bomb.row == context.player_row && bomb.col == context.player_col));

	int time_left = _combat_manager.getRandomInt(MIN_BOMB_TIME_IN_MS, MAX_BOMB_TIME_IN_MS) - (context.bomb_wave - 1) * WAVE_SPEED_UP_IN_MS;
	if (context.hard_mode)
		time_left -= HARD_SPEED_UP_IN_MS;
	time_left = std::max(time_left, FASTEST_BOMB_TIME_IN_MS);

	bomb.explode_time = std::chrono::steady_clock::now() + std::chrono::milliseconds(time_left);
	context.bombs.push_back(bomb);
}


// the explosion touches all the row and all the column of the bomb
void						SwatchlingsBehavior::explodeBomb(CombatContext& context, Bomb& bomb) const {
	bomb.exploded = true;
	bomb.explosion_frames = EXPLOSION_FRAMES;

	if (context.player_row == bomb.row || context.player_col == bomb.col) {
		context.bombs_hit++;
		context.just_hit = true;
	}
}


// one frame = one line for the protocol. The rows are separated by GRID_ROW_SEPARATOR, the client draws the grid
std::string					SwatchlingsBehavior::drawGrid(const CombatContext& context) const {
	std::string grid = "[ ";
	const auto warning_time = std::chrono::steady_clock::now() + std::chrono::milliseconds(BOMB_WARNING_IN_MS);

	for (int row = 0; row < GRID_SIZE; row++) {
		if (row > 0)
			grid += GRID_ROW_SEPARATOR;

		for (int col = 0; col < GRID_SIZE; col++) {
			bool bomb_here = false;
			bool explosion_here = false;
			bool warning_here = false;

			for (const Bomb& bomb : context.bombs) {
				if (bomb.exploded && (bomb.row == row || bomb.col == col))
					explosion_here = true;
				else if (!bomb.exploded && bomb.row == row && bomb.col == col) {
					bomb_here = true;
					warning_here = bomb.explode_time <= warning_time;
				}
			}

			if (row == context.player_row && col == context.player_col)
				grid += context.just_hit ? "💔" : "💗";

			// a bomb that is still active stays visible under the explosion of an other one
			else if (bomb_here)
				grid += warning_here ? "🧨" : "💣";

			else if (explosion_here)
				grid += "💥";

			else
				grid += "⬛";
		}
	}

	return grid + " ]";
}

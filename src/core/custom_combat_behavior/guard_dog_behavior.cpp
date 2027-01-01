/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   guard_dog_behavior.cpp                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 14:34:46 by roandrie          #+#    #+#             */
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
# include "core/custom_combat_behavior/GuardDogBehavior.hpp"
# include "config/config_messages.h"


# define MAX_EXCITEMENT			3

# define MIN_NUMBER_OF_BONES	6
# define MAX_NUMBER_OF_BONES	10
# define MIN_BONES_SPACE		5
# define MAX_BONES_SPACE		7
# define HARD_MIN_BONES			7
# define HARD_MAX_BONES			10
# define HARD_MAX_BONES_SPACE	6
# define HARD_BONES_PER_LEVEL	2
# define ORANGE_BONE_CHANCE		50
# define TRACK_WIDTH			14
# define JUMP_FRAME				2
# define LANDING_FRAMES			2
# define DAMAGE_DIVIDER			3
# define TREAT_DIVIDER			2

# define ACT_PET	"pet"
# define ACT_PLAY	"play"
# define ACT_FEED	"feed"
# define ACT_IGNORE	"ignore"


// ============================================================================
// =====================       CONSTRUCTOR      ===============================
// ============================================================================
GuardDogBehavior::GuardDogBehavior(DialogueManager& dialogue_manager, CombatManager& combat_manager):
	CombatBehavior(dialogue_manager, combat_manager) {}


// ============================================================================
// =====================         PUBLIC      ==================================
// ============================================================================
EnemyTurnResult				GuardDogBehavior::enemyTurn(Player* player, Entity* entity, CombatContext& context) {
	std::ignore = player;

	EnemyTurnResult result;

	context.bones.clear();
	context.bones_hit = 0;
	context.dog_jump_tick = 0;

	int position = TRACK_WIDTH - 1;
	if (context.hard_mode)
		context.bones_count = _combat_manager.getRandomInt(HARD_MIN_BONES, HARD_MAX_BONES) + context.hard_level * HARD_BONES_PER_LEVEL;
	else
		context.bones_count = _combat_manager.getRandomInt(MIN_NUMBER_OF_BONES, MAX_NUMBER_OF_BONES);

	for (int i = 0; i < context.bones_count; i++) {
		Bone bone;
		bone.pos = position;
		bone.orange = _combat_manager.getRandomInt(1, 100) <= ORANGE_BONE_CHANCE;
		context.bones.push_back(bone);
		position += _combat_manager.getRandomInt(MIN_BONES_SPACE, context.hard_mode ? std::max(MIN_BONES_SPACE, HARD_MAX_BONES_SPACE - context.hard_level) : MAX_BONES_SPACE);
	}

	result.messages.push_back(entity->getName() + " throws bones! 🟦 blue: DON'T jump. 🟧 orange: press [SPACE] to jump over it!");
	result.messages.push_back(COMBAT_MINIGAME_START);
	context.next_frame = std::chrono::steady_clock::now();

	return result;
}


InputResult					GuardDogBehavior::resolveEnemyTurn(Player* player, Entity *entity, CombatContext &context, const std::optional<std::string> &input) {
	std::ignore = input;

	InputResult result;

	if (context.bones_hit == 0)
		result.messages.push_back("You dodged all the bones!");
	else
		result.messages.push_back("Bones that hit you: " + std::to_string(context.bones_hit) + "/" + std::to_string(context.bones_count));

	int damage = context.bones_hit * std::max(1, entity->getAttackValue() / DAMAGE_DIVIDER);

	// the treat calms him down for one attack
	if (context.dog_fed_this_turn) {
		damage /= TREAT_DIVIDER;
		context.dog_fed_this_turn = false;
		if (context.bones_hit > 0)
			result.messages.push_back("Guard Dog is still chewing the treat, the bones hurt less.");
	}

	result.messages.push_back(_combat_manager.enemyDealDamage(player, entity, damage, context));

	return result;
}


std::string					GuardDogBehavior::nextFrame(CombatContext &context) {
	for (Bone& bone : context.bones)
		bone.pos--;

	if (!context.bones.empty() && context.bones.front().pos < 0)
		context.bones.erase(context.bones.begin());

	if (context.bones.empty())
		context.next_frame.reset();

	// a bone reaches the player: blue hits if he is in the air, orange hits if he is on the ground
	context.dog_just_hit = false;
	if (!context.bones.empty() && context.bones.front().pos == 0) {
		bool in_the_air = context.dog_jump_tick > LANDING_FRAMES;

		if (context.bones.front().orange != in_the_air) {
			context.bones_hit++;
			context.dog_just_hit = true;
		}
	}

	std::string track = drawTrack(context);

	if (context.dog_jump_tick > 0)
		context.dog_jump_tick--;

	return track;
}


void						GuardDogBehavior::jump(CombatContext &context) {
	if (context.dog_jump_tick == 0)
		context.dog_jump_tick = JUMP_FRAME + LANDING_FRAMES;
}


// ============================================================================
// =====================         PRIVATE      =================================
// ============================================================================
std::vector<std::string>	GuardDogBehavior::getActionNames() const {
	return {ACT_PET, ACT_PLAY, ACT_FEED, ACT_IGNORE};
}


// Like Greater Dog: IGNORE makes him come, PET makes him excited, PLAY when he is excited enough
std::optional<ActReturn>	GuardDogBehavior::actSpecific(Enemy* enemy, CombatContext& context, const std::string& action) {
	ActReturn result;

	// not the good action
	if (action != ACT_PET && action != ACT_PLAY && action != ACT_FEED && action != ACT_IGNORE)
		return std::nullopt;

	// enemy can be spared
	if (enemy->getCanBeSparedState()) {
		result.message = _dialogue_manager.getCanSpareText(enemy->getID());
		result.next_turn = false;
		return result;
	}

	if (action == ACT_IGNORE) {
		result.message = _dialogue_manager.getLine(enemy->getID(), "act_ignore").value_or("You ignore the dog.");

		if (!context.dog_is_close) {
			context.dog_is_close = true;
			result.message += " Guard Dog comes closer to get your attention!";
		}
	}

	else if (action == ACT_PET) {
		// too far
		if (!context.dog_is_close)
			result.message = _dialogue_manager.getLine(enemy->getID(), "act_pet_1").value_or("Guard Dog is too far away.");

		else {
			result.message = _dialogue_manager.getLine(enemy->getID(), "act_pet_2").value_or("You pet the dog.");
			context.dog_excitement = std::min(context.dog_excitement + 1, MAX_EXCITEMENT);
			result.message += " " + _dialogue_manager.getLine(enemy->getID(), "check_" + std::to_string(context.dog_excitement)).value_or("");
		}
	}

	else if (action == ACT_PLAY) {
		// not excited enough
		if (context.dog_excitement < MAX_EXCITEMENT)
			result.message = _dialogue_manager.getLine(enemy->getID(), "act_play_1").value_or("Guard Dog is not excited enough.");

		else {
			result.message = _dialogue_manager.getLine(enemy->getID(), "act_play_2").value_or("You play with the dog.");
			enemy->setCanBeSparedState(true);
			result.message += " " + _dialogue_manager.getCanSpareText(enemy->getID());
		}
	}

	// only one treat by combat
	else if (!context.dog_fed) {
		context.dog_fed = true;
		context.dog_fed_this_turn = true;
		result.message = _dialogue_manager.getLine(enemy->getID(), "act_feed_1").value_or("You give a treat.");
		result.message += " Guard Dog will be gentler on his next attack.";
	}

	else
		result.message = _dialogue_manager.getLine(enemy->getID(), "act_feed_2").value_or("Guard Dog doesn't want your food.");

	return result;
}


// the check text depends on the excitement (check_default, then check_1 to check_3)
const std::string			GuardDogBehavior::getCheckStatus(Enemy* enemy, const CombatContext& context) const {
	std::string result;

	result = enemy->getName() + ": HP: " + std::to_string(enemy->getHealth()) + " | Attack: " + std::to_string(enemy->getAttackValue()) + " | ";

	if (enemy->getCanBeSparedState())
		result += _dialogue_manager.getCanSpareText(enemy->getID());

	else if (enemy->getMaxHealth() / 3 > enemy->getHealth())
		result += _dialogue_manager.getLowHPText(enemy->getID());

	else if (context.dog_excitement > 0)
		result += _dialogue_manager.getLine(enemy->getID(), "check_" + std::to_string(context.dog_excitement)).value_or("");

	else
		result += _dialogue_manager.getCheckDialogue(enemy->getID());

	if (!context.dog_is_close)
		result += " It stays far from you.";

	return result;
}


std::string					GuardDogBehavior::drawTrack(const CombatContext &context) const {
	std::string track = "[ ";

	for (int i = 0; i < TRACK_WIDTH; i++) {
		const auto bone = std::find_if(context.bones.begin(), context.bones.end(), [i](const Bone& b) { return b.pos == i; });
		bool bone_here = bone != context.bones.end();

		if (i == 0) {
			if (context.dog_just_hit)
				track += "💔";
			else if (context.dog_jump_tick > LANDING_FRAMES)
				track += "🔺";
			else
				track += "❤️";
		}
		else if (bone_here)
			track += bone->orange ? "🟧" : "🟦";
		else
			track += "▪️";

		track += " ";
	}

	return track += "]";
}

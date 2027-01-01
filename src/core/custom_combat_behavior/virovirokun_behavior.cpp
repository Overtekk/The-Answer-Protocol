/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   virovirokun_behavior.cpp                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 15:44:29 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/29 14:34:00 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <algorithm>
# include <chrono>
# include <cstddef>
# include <optional>
# include <tuple>
# include <string>
# include <vector>

# include "core/custom_combat_behavior/VirovirokunBehavior.hpp"
# include "base_class/entities/Entity.hpp"
# include "base_class/entities/Enemy.hpp"
# include "base_class/entities/Player.hpp"
# include "core/CombatManager.hpp"
# include "core/CombatTypes.hpp"
# include "core/DialogueManager.hpp"


# define CURE_NEEDED 					3
# define QUESTION_TIME_IN_SEC			25
# define FIRST_TIME_DODGE_TIME_IN_SEC	15
# define DODGE_TIME_IN_SEC				10
# define HARD_DODGE_TIME_IN_SEC			5
# define FASTEST_DODGE_TIME_IN_SEC		3

# define DODGE_RIGHT	"dodge right"
# define DODGE_LEFT		"dodge left"


namespace {
	const std::vector<Question> QUESTIONS = {
		{ "Your computer sneezed. What do you do?", { "Say bless you and run the antivirus", "Pour soup in the USB port", "Sneeze back to assert dominance" }, 1 },
		{ "Queen offers you free battery acid. You:", { "Chug it", "Politely decline and drink water", "Ask for a bigger straw" }, 2 },
		{ "A popup says you won 1000000 KROMER. What is it?", { "Your lucky day", "A [[BIG SHOT]] investment", "Definitely a virus" }, 3 },
		{ "How do you cure a slow Internet?", { "Yell at the router", "Restart the router", "Feed the router some cheese" }, 2 },
		{ "What is the safest password?", { "A long and unique one", "password123", "QueenIsCool, written on your forehead" }, 1 },
		{ "A Werewire has cables in its head. First aid?", { "Pull really hard", "Plug in a toaster", "Unplug it gently" }, 3 },
		{ "Berdly says he has a fever of 9000 IQ. You prescribe:", { "Applause", "Rest, and less talking", "A trophy" }, 2 },
		{ "An email from a stranger has a file named cure.exe. You:", { "Delete it", "Open it twice to be sure", "Forward it to Noelle" }, 1 },
		{"You want to open gaster_files.exe. How do you open it?", { "Right know. You want the truth", "In a secure environment", "You disable your antivirus because it won't run with it on" }, 2},
		{"Your screen turns black. What do you do?", {"Punch the screen", "Ask your screen to turn back", "Make sure the HDMI is still plugged in"}, 3},
		{"Someone hacked into your account. What do you do?", {"Change the account password, just in case", "Nothing, it's hacked so rip", "Find the hacker and beg it to give back your account"}, 1},
		{ "Spamton offers you a [[FREE]] kidney. You:", { "Ask for two", "Hang up on that salesman", "Pay with your credit card number" }, 2 },
		{ "Your mouse stopped moving. What is your first move?", { "Give it some cheese", "Call a veterinarian", "Check its battery or cable" }, 3 },
		{ "A website asks to accept ALL the cookies. You:", { "Only accept the necessary ones", "Eat your keyboard", "Bring milk" }, 1 },
		{ "Swatchling serves you a USB stick found on the floor. You:", { "Plug it in immediately", "Do not plug it in", "Lick it to check for viruses" }, 2 },
		{ "How do you stop a virus from spreading?", { "Send it to all your friends", "Hide it in a folder named NOT_A_VIRUS", "Keep your software up to date" }, 3 },
		{ "Noelle's laptop is overheating. What do you suggest?", { "Free the air vents", "Put it in the freezer", "Tell it to calm down" }, 1 },
		{ "Queen wants your search history. You:", { "Print it as a poster", "Say it is private", "Sing it dramatically" }, 2 },
		{ "A stranger online asks for your password to help you. You:", { "Give it, so polite", "Give only the first half", "Refuse and report them" }, 3 },
		{ "What does a healthy computer need before a big update?", { "A backup", "A motivational speech", "A nap on the keyboard" }, 1 },
	};

	const std::vector<std::string> FAILED_MSG = {
		{"Virovirokun sneezes on your keyboard"},
		{"Virovirokun didn't seems fine"},
		{"Virovirokun put a interrogation mark in his eyes"},
		{"Virovirokun wants to call a better antivirus"},
		{"Virovirokun feels wrong"},
		{"Virovirokun dit not make it"}
	};

	// format a question in this style: "Question? 1) ... 2) ... 3) ..."
	std::string	format_question(const Question& question) {
		std::string line = question.text;

		for (size_t i = 0; i < question.choices.size(); i++)
			line += "  " + std::to_string(i + 1) + ") " + question.choices[i];

		return line;
	}
}


// ============================================================================
// =====================       CONSTRUCTOR      ===============================
// ============================================================================
VirovirokunBehavior::VirovirokunBehavior(DialogueManager& dialogue_manager, CombatManager& combat_manager):
	CombatBehavior(dialogue_manager, combat_manager) {}


// ============================================================================
// =====================         PUBLIC      ==================================
// ============================================================================
EnemyTurnResult	VirovirokunBehavior::enemyTurn(Player* player, Entity* entity, CombatContext& context) {
	std::ignore = player;
	std::ignore = entity;

	EnemyTurnResult result;

	int r_index;
	r_index = _combat_manager.getRandomInt(0, 1);

	if (r_index == 0) {
		context.expected_dodge = DODGE_RIGHT;
		result.messages.push_back("A syringe is coming from the LEFT! Type \"dodge left\" or \"dodge right\"!");
	}
	else {
		context.expected_dodge = DODGE_LEFT;
		result.messages.push_back("A syringe is coming from the RIGHT! Type \"dodge left\" or \"dodge right\"!");
	}

	result.waiting_input = true;

	if (context.hard_mode)
		result.time_limit = std::chrono::seconds(std::max(FASTEST_DODGE_TIME_IN_SEC, HARD_DODGE_TIME_IN_SEC - context.hard_level));
	else if (context.first_turn) {
		result.time_limit = std::chrono::seconds(FIRST_TIME_DODGE_TIME_IN_SEC);
		context.first_turn = false;
	}
	else
		result.time_limit = std::chrono::seconds(DODGE_TIME_IN_SEC);

	return result;
}


InputResult	VirovirokunBehavior::resolveEnemyTurn(Player* player, Entity *entity, CombatContext &context, const std::optional<std::string> &input) {
	InputResult result;

	// dodge success
	if (input && *input == context.expected_dodge) {
		result.messages.push_back("Dodged!");
		return result;
	}

	// dodge failed
	result.messages.push_back("FAILED. The syringe pricks you in the chest.");

	int damage = entity->getAttackValue() * (CURE_NEEDED - context.cure_count) / CURE_NEEDED;
	damage = std::max(1, damage);

	result.messages.push_back(_combat_manager.enemyDealDamage(player, entity, damage, context));

	return result;
}


// ============================================================================
// =====================         PRIVATE      =================================
// ============================================================================
std::vector<std::string>	VirovirokunBehavior::getActionNames() const {
	return {"cure"};
}


std::optional<ActReturn>	VirovirokunBehavior::actSpecific(Enemy* enemy, CombatContext& context, const std::string& action) {
	ActReturn result;

	// player have choosen a answer to a question (act 1 ... act 2 ... act 3)
	if (context.pending_question.has_value()) {
		for (size_t i = 0; i < context.pending_question->choices.size(); i++) {
			if (action == std::to_string(i + 1)) {

				// good answer
				if (static_cast<int>(i + 1) == context.pending_question->correct) {
					context.cure_count++;
					result.message = _dialogue_manager.getLine(enemy->getID(), "act_" + std::to_string(context.cure_count)).value_or("Virovirokun looks better.");

					if (context.cure_count >= CURE_NEEDED)
						enemy->setCanBeSparedState(true);
				}
				// wrong answer
				else {
					int index;
					index = _combat_manager.getRandomInt(0, static_cast<int>(FAILED_MSG.size() - 1));
					result.message = FAILED_MSG[index];
				}

				context.pending_question.reset();
				context.answer_deadline.reset();
				return result;
			}
		}
	}

	// not the good action
	if (action != "cure")
		return std::nullopt;

	// enemy can be spared so no need to have a new question
	if (enemy->getCanBeSparedState()) {
		result.message = "Virovirokun is already healthy!";
		result.next_turn = false;
		return result;
	}

	// choose a question only if no questions are choosen
	if (!context.pending_question.has_value()) {
		// everything i've been asked
		if (context.asked_questions.size() >= QUESTIONS.size())
			context.asked_questions.clear();

		// get a random new index for a new question
		int index;
		do {
			index = _combat_manager.getRandomInt(0, static_cast<int>(QUESTIONS.size()) - 1);
		} while (std::find(context.asked_questions.begin(), context.asked_questions.end(), index) != context.asked_questions.end());

		context.asked_questions.push_back(index);
		context.pending_question = QUESTIONS[index];
		context.answer_deadline = std::chrono::steady_clock::now() + + std::chrono::seconds(QUESTION_TIME_IN_SEC);;
	}

	result.message = format_question(*context.pending_question);
	result.message += " | Answer with \"ACT [number]\". You have " + std::to_string(QUESTION_TIME_IN_SEC) + " seconds to answer.";
	result.next_turn = false;
	return result;
}

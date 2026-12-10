/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   CombatTypes.hpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 10:31:04 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/10 16:11:54 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

# include <string>
# include <vector>
# include <chrono>
# include <optional>


enum class CrowState { SLEEP, WARN, WATCH };


// Return of an action
struct ActReturn {
	std::string	message;
	bool	next_turn = true;

	std::chrono::milliseconds	extra_delay{0};
};


// Personal "mini-games" of a custom battle
struct Question {
	std::string					text;
	std::vector<std::string>	choices;
	int							correct = 1;
};


// State of a combat
struct CombatContext {
	// for virovirokun
	std::optional<Question>	pending_question;
	std::vector<int>		asked_questions;
	std::string				expected_dodge;
	int						cure_count = 0;
	std::optional<std::chrono::steady_clock::time_point>	answer_deadline;

	// for maus
	int	maus_caught = 0;
	int	space_pressed = 0;
	int mause_attacking = 0;
	std::vector<int>	mause_pos;
	int	jump_tick = 0;
	int	mause_hit = 0;
	std::optional<std::chrono::steady_clock::time_point>	next_frame;

	// for kawkaw
	bool	is_space_pressed = false;
	int		number_to_find = 0;
	int		number_get_by_player = -1;
	int		current_number = -1;
	std::optional<std::chrono::steady_clock::time_point>	next_number;
	CrowState	crow_state = CrowState::SLEEP;
	int			path_length = 0;
	int			crow_frames = 0;
	int			attack_frames = 0;
	int			heart_pos = 0;
	int			pecks = 0;
	bool		has_moved = false;
	bool		just_pecked = false;
	bool		peck_done = false;

	std::optional<std::chrono::steady_clock::time_point>	minigame_deadline;
	std::chrono::steady_clock::time_point					last_press;
	bool	first_turn = true;
	bool	finish_combat = false;
};


// What the enemy does when its turn starts
struct EnemyTurnResult {
	std::vector<std::string>	messages;
	bool						waiting_input = false; // player must answer
	std::chrono::milliseconds	time_limit{0};
};


// What happens when the player answered (or when the time is over)
struct InputResult {
	std::vector<std::string>	messages;
	bool						finished = true; // invalid answer
};

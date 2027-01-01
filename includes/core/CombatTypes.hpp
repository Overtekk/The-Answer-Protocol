/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   CombatTypes.hpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 10:31:04 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/29 14:34:00 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

# include <string>
# include <vector>
# include <chrono>
# include <optional>


enum class CrowState { SLEEP, WARN, WATCH };

// from the coldest to the warmest (the order is important)
enum class OutfitColor { BLUE, GREEN, YELLOW, ORANGE, RED };


enum class QueenAttack { ACID, BOMBS, BONES, ROLLS, SYRINGE, CROW, MICE, NONE };


enum class KRoundAttack { ROLL, LANES, KNIGHTS, BOOMERANG, NONE };
enum class RollKind { ROLL, BOUNCE, BOOMERANG };


// Something that comes on the track of K.Round: only BOUNCE must not be jumped
struct Roll {
	RollKind	kind = RollKind::ROLL;
	int			pos = 0;
	int			speed = 1;
	int			dir = -1;
	int			turn_pos = 0;
	int			lane = 0;
};


// Knight of the K.Round attack: it strikes its cell and the cells in L
struct Knight {
	int		row = 0;
	int		col = 0;
};


// Acid bottle of the Queen attack
struct AcidBottle {
	int		col = 0;
	bool	landed = false;
	int		splash_frames = 0;
	std::chrono::steady_clock::time_point	land_time;
};


// Bone of the Guard Dog attack: blue = don't jump, orange = jump
struct Bone {
	int		pos = 0;
	bool	orange = false;
};


// Bomb of the Swatchlings attack
struct Bomb {
	int		row = 0;
	int		col = 0;
	bool	exploded = false;
	int		wave = 0;	// the bombs appear by waves
	int		explosion_frames = 0;	// frames left before the explosion disappears
	std::chrono::steady_clock::time_point	explode_time;
};


// Return of an action
struct ActReturn {
	std::string	message;
	bool	next_turn = true;

	std::chrono::milliseconds	extra_delay{0};
	bool	end_combat = false;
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

	// for k.round
	int						crown_bows = 0;
	KRoundAttack			round_attack = KRoundAttack::NONE;
	std::vector<Roll>		rolls;
	std::vector<Knight>		knights;
	std::chrono::steady_clock::time_point	knights_strike_time;
	int						knights_waves_left = 0;
	int						knights_wave = 0;
	int						knights_strike_frames = 0;
	int						round_row = 0;
	int						round_col = 0;
	int						round_hits = 0;
	int						round_jump_tick = 0;
	bool					round_just_hit = false;

	// for queen (she uses the attacks of the others in hard mode)
	bool						hard_mode = false;
	int							hard_level = 0;
	int							bonus_damage = 0;
	int							damage_cap = 0;
	int							queen_phase = 0;
	QueenAttack					queen_attack = QueenAttack::NONE;
	std::vector<AcidBottle>		acid_bottles;
	std::chrono::steady_clock::time_point	next_bottle;
	int							acid_left = 0;
	int							acid_count = 0;
	int							acid_spawned = 0;
	int							acid_hit = 0;
	int							acid_col = 0;
	bool						acid_just_hit = false;

	// for guard dog
	bool				dog_is_close = false;
	int					dog_excitement = 0;
	bool				dog_fed = false;			// only one treat by combat
	bool				dog_fed_this_turn = false;	// the next attack is gentler
	std::vector<Bone>	bones;
	int					bones_count = 0;
	int					bones_hit = 0;
	int					dog_jump_tick = 0;
	bool				dog_just_hit = false;

	// for swatchlings
	std::vector<OutfitColor>	outfits;
	std::vector<Bomb>			bombs;
	int			bomb_wave = 0;	// last wave that appeared
	int			bombs_left = 0;	// bombs that have not appeared yet
	int			bombs_hit = 0;
	int			player_row = 0;
	int			player_col = 0;
	bool		just_hit = false;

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

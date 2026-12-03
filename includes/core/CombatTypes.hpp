/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   CombatTypes.hpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 10:31:04 by roandrie          #+#    #+#             */
/*   Updated: 2026/11/30 14:49:04 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

# include <string>
# include <vector>
# include <chrono>


// Return of an action
struct ActReturn {
	std::string	message;
	bool	next_turn = true;
};


// State of a combat
struct CombatContext {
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

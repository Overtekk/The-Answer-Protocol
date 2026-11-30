/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   CombatTypes.hpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 10:31:04 by roandrie          #+#    #+#             */
/*   Updated: 2026/11/30 10:36:48 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

# include <string>


// Return of an action
struct ActReturn {
	std::string	message;
	bool	next_turn = true;
};


// State of a combat
struct CombatContext {
};

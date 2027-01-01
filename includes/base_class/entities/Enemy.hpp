/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Enemy.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/06 10:10:24 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/29 14:05:03 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

# include <string>

# include "Entity.hpp"
# include "config/Enums.hpp"


// * REPRESENT AN ENEMY *
class Enemy : public Entity {
	private:

		bool	_have_been_spared = false;
		bool	_can_be_spared = false;
		bool	_have_been_attacked = false;
		bool	_have_been_defeated = false;

	public :
		// --- CONSTRUCTOR ---
		Enemy(
			const std::string& id, const std::string& name, const std::string& description,
			EnemyType type, int health
		);
		// --- DESTRUCTOR ---
		~Enemy() override = default;

		bool	getCanBeSparedState();
		bool	hasBeenAttacked();
		bool	hasBeenSpared();
		bool	hasBeenDefeated();

		void	setCanBeSparedState(bool new_state);
		void	changeAttackedState(bool new_state);
		void	changeSparedState(bool new_state);
		void	changeDefeatedState(bool new_state);
};

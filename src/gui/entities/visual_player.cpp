/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   visual_player.cpp                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/25 11:07:51 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/10 10:24:33 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <tuple>
# include <string>

# include "gui/entities/VisualPlayer.hpp"


VisualPlayer::VisualPlayer(
			const std::string id, // player inherit from entity so it's ok to pass player to VisualEntity
			const Texture2D &texture,
			std::tuple<int, int> sprite_dim,
			float scale
) : VisualEntity(id, texture, sprite_dim, scale) {}

void	VisualPlayer::updateMovement() {}

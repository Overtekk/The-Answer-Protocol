/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   VisualPlayer.hpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/21 14:48:27 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/10 10:09:18 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

# include <string>
# include <tuple>

# include "gui/entities/VisualEntity.hpp"


class VisualPlayer : public VisualEntity {
	public:
		VisualPlayer(
			const std::string id, // player inherit from entity so it's ok to pass player to VisualEntity
			const Texture2D &texture,
			std::tuple<int, int> sprite_dim,
			float scale
		);

	void updateMovement() override;
};

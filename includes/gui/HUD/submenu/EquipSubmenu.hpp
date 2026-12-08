/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   EquipSubmenu.hpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: npillet <npillet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 10:48:53 by npillet           #+#    #+#             */
/*   Updated: 2026/12/08 09:37:07 by npillet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "gui/HUD/submenu/SubmenuInterface.hpp"
# include "gui/connection/ServerLink.hpp"
# include "gui/data/VisualWorldState.hpp"
# include "config/LoadedAssets.hpp"
# include "raylib.h"

# pragma once

class EquipSubmenu : public SubmenuInterface {
	private:
		// Text constants
		// float		_text_scale = 2.0;
		// float		_spacing = 10.0;
		// Vector2		_use_size;
		// Vector2		_toss_size;
		// Vector2		_key_size;
		// float		_text_offset;
		// float		_text_offset = 10; // offset betwen the start of the text and the edge of the box

	public:
		EquipSubmenu(
			VisualWorldState &data,
			ServerLink &link,
			LoadedAssets &assets,
			float scale = 1.0f
		);

		void	updateSubmodul();

		void	drawSubmenu();

		~EquipSubmenu() = default;
};

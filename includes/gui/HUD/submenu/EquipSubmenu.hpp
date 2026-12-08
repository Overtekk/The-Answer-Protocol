/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   EquipSubmenu.hpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: npillet <npillet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 10:48:53 by npillet           #+#    #+#             */
/*   Updated: 2026/12/08 15:46:09 by npillet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "gui/HUD/submenu/SubmenuInterface.hpp"
# include "gui/connection/ServerLink.hpp"
# include "gui/data/VisualWorldState.hpp"
# include "gui/Items/VisualItemWeapon.hpp"
# include "config/LoadedAssets.hpp"
# include "raylib.h"

# pragma once

class EquipSubmenu : public SubmenuInterface {
	private:
		// Text constants
		float	_text_scale = 20.0f;
		float	_spacing = 1.0f;
		Vector2	_weapon_start_pos;

		// VisualItemWeapon*				_main_weapon;
		std::vector<VisualItemWeapon*>	_weapons;
		int								_index = 0;
		bool							tmp = false;

		void	_updateIndex();
		void	_drawWeapons();

	public:
		EquipSubmenu(
			VisualWorldState &data,
			ServerLink &link,
			LoadedAssets &assets,
			float scale = 1.0f
		);

		void	updateSubmodul();
		void	drawSubmenu();

		void	getWeaponInventory();

		~EquipSubmenu() = default;
};

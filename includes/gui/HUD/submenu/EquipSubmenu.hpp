/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   EquipSubmenu.hpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: npillet <npillet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 10:48:53 by npillet           #+#    #+#             */
/*   Updated: 2026/12/14 10:54:54 by npillet          ###   ########.fr       */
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
		float	_spacing = 1.0f;

		Vector2	_stats_start_pos;
		Vector2	_weapons_start_pos;
		Vector2	_main_weapon_start_pos;

		// Icons constants
		Vector2	_player_start_pos;
		Vector2	_icon_stats_start_pos;
		Vector2	_icon_weapons_start_pos;
		Vector2	_icon_main_weapon_start_pos;

		// Icons images
		Rectangle					_player_src;
		Rectangle					_big_sword_src;
		Rectangle					_swish_src;
		Rectangle					_sword_src;
		Rectangle					_shield_src;
		Rectangle					_magic_src;
		std::vector<Rectangle>		_stats_icons;

		std::string						_main_weapon;
		std::vector<VisualItemWeapon*>	_weapons;
		std::vector<std::string>		_stats;
		int								_index = 0;
		bool							tmp = false;

		void	_updateIndex();
		void	_drawWeapons();
		void	_drawStats();

	public:
		EquipSubmenu(
			VisualWorldState &data,
			ServerLink &link,
			LoadedAssets &assets,
			float scale = 1.0f
		);

		int		updateSubmodul();
		void	drawSubmenu();

		void	getWeaponInventory();
		void	getPlayerStats();

		~EquipSubmenu() = default;
};

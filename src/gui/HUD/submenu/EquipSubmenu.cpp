/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   EquipSubmenu.cpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: npillet <npillet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 10:51:47 by npillet           #+#    #+#             */
/*   Updated: 2026/12/08 09:56:15 by npillet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "raylib.h"
# include "gui/HUD/submenu/EquipSubmenu.hpp"
# include "gui/HUD/submenu/SubmenuInterface.hpp"
# include "gui/connection/ServerLink.hpp"
# include "gui/data/VisualWorldState.hpp"
# include "config/LoadedAssets.hpp"

EquipSubmenu::EquipSubmenu(VisualWorldState &data, ServerLink &link, LoadedAssets &assets, float scale):
	SubmenuInterface(data, link, assets, scale)
{
	_background_src = {536, 1027, 542, 341};
	_background_dest = {GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f, 521 * _scale, 291 *_scale};
}

void EquipSubmenu::updateSubmodul() {
	;
}

void EquipSubmenu::drawSubmenu() {
	DrawTexturePro(
		_assets.sprites.at("HUD"),
		_background_src,
		_background_dest,
		{_background_dest.width / 2, _background_dest.height / 2}, 0.0f, WHITE);
}

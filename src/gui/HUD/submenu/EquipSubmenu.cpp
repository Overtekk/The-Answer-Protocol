/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   EquipSubmenu.cpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: npillet <npillet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 10:51:47 by npillet           #+#    #+#             */
/*   Updated: 2026/12/08 15:49:10 by npillet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "raylib.h"
# include "gui/HUD/submenu/EquipSubmenu.hpp"
# include "gui/HUD/submenu/SubmenuInterface.hpp"
# include "gui/connection/ServerLink.hpp"
# include "gui/data/VisualWorldState.hpp"
# include "config/LoadedAssets.hpp"
# include <nlohmann/json.hpp>

using json = nlohmann::json;

EquipSubmenu::EquipSubmenu(VisualWorldState &data, ServerLink &link, LoadedAssets &assets, float scale):
	SubmenuInterface(data, link, assets, scale)
{
	_background_src = {536, 1027, 542, 341};
	_background_dest = {GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f, 521 * _scale, 291 *_scale};

	_weapon_start_pos.x = _background_dest.x - _background_dest.width / 2 + 10;
	_weapon_start_pos.y = _background_dest.y - _background_dest.width / 2
		+ MeasureTextEx(_assets.font, "WEAPONS", _text_scale, _spacing).y + 10;
}

void	EquipSubmenu::updateSubmodul() {
	if (tmp == false)
		getWeaponInventory();

	this->_updateIndex();
}

void	EquipSubmenu::drawSubmenu() {
	DrawTexturePro(
		_assets.sprites.at("HUD"),
		_background_src,
		_background_dest,
		{_background_dest.width / 2, _background_dest.height / 2},
		0.0f,
		WHITE
	);

	_drawWeapons();
}

void	EquipSubmenu::getWeaponInventory() {
	std::string	reply;
	int			start;
	int			end;

	reply = _link.inventory();
	if (reply == "")
		return;

	start = reply.find("[") + 1;
	end = reply.find("|");

	_weapons.clear();
	for (auto item_data : json::parse(reply.substr(reply[start], end - start))) {
		if (item_data[1] == "weapon")
			_weapons.push_back(_data.getAddWeapon(item_data[0]));
	}
	this->tmp = true;
}

void	EquipSubmenu::_updateIndex() {
	int	nb_weapon = _weapons.size();

	if (_weapons.empty())
		return;

	if (IsKeyReleased(KEY_W) == true or IsKeyReleased(KEY_UP) == true) {
		_index -= 1;
		if (_index < 0)
			_index = nb_weapon - 1;
	}

	else if (IsKeyReleased(KEY_S) == true or IsKeyReleased(KEY_DOWN) == true)
		_index = (_index + 1) % nb_weapon;
}

void	EquipSubmenu::_drawWeapons() {
	std::string	id;
	float		y_offset = 10;

	for (size_t i = 0; i < _weapons.size(); i++) {
		id = _weapons.at(i)->getID();
		DrawTextEx(
			_assets.font,
			id.c_str(),
			{_weapon_start_pos.x, _weapon_start_pos.y + y_offset},
			_text_scale,
			_spacing,
			WHITE
		);
		y_offset += 10 + MeasureTextEx(_assets.font, id.c_str(), _text_scale, _spacing).y;
	}
}

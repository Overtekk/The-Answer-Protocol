/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   EquipSubmenu.cpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbuchy <nbuchy@student.42lehavre.fr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 10:51:47 by npillet           #+#    #+#             */
/*   Updated: 2026/12/14 11:47:26 by nbuchy           ###   ########.fr       */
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

	_player_src = {0, 0, 19, 38};
	_big_sword_src = {6, 301, 13, 18};
	_swish_src = {30, 323, 10, 12};
	_sword_src = {6, 323, 10, 12};
	_shield_src = {42, 323, 10, 12};
	_magic_src = {54, 323, 10, 12};

	_player_start_pos.x = _background_dest.x + _background_dest.width / 5.8;
	_player_start_pos.y = _background_dest.y + _background_dest.height / 10;

	_stats_start_pos.x = _background_dest.width - 330;
	_stats_start_pos.y = _background_dest.y - 15;
	_icon_stats_start_pos.x = _stats_start_pos.x - 25;
	_icon_stats_start_pos.y = _stats_start_pos.y - 3;

	_stats = {"Health:", "Attack:","Defense:", "Magic:"};
	_stats_icons = {_swish_src, _big_sword_src, _shield_src, _magic_src};

	_main_weapon_start_pos.x = _background_dest.width / 2 + 170;
	_main_weapon_start_pos.y = _background_dest.y - _background_dest.height / 2 + _font_height + 20;
	_icon_main_weapon_start_pos.x = _main_weapon_start_pos.x - 25;
	_icon_main_weapon_start_pos.y = _main_weapon_start_pos.y + 20;

	_weapons_start_pos.x = _background_dest.width / 2 + 210;
	_weapons_start_pos.y = _background_dest.y - 15;
	_icon_weapons_start_pos.x = _weapons_start_pos.x - 20;
	_icon_weapons_start_pos.y = _weapons_start_pos.y - 2;
}

int	EquipSubmenu::updateSubmodul() {
	if (tmp == false)
		getWeaponInventory();

	if (IsKeyReleased(KEY_ESCAPE))
	{
		this->tmp = false;
		return (false);
	}

	this->_updateIndex();
	return (true);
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

	DrawTexturePro(
		_assets.sprites.at("player"),
		_player_src,
		{_player_start_pos.x, _player_start_pos.y, _player_src.width * 2, _player_src.height * 2},
		{_background_dest.width / 2, _background_dest.height / 2},
		0.0f,
		WHITE
	);

	this->_drawWeapons();
	this->_drawStats();
}

void	EquipSubmenu::getWeaponInventory() {
	std::string	reply;
	json		json_reply;
	int			start;
	int			end;
	int			i = 0;

	reply = _link.inventory();
	if (reply == "")
		return;

	start = reply.find("[");
	end = reply.find("|");
	json_reply = json::parse(reply.substr(start, end - start));

	_weapons.clear();
	for (auto item_data : json_reply) {
		if (i == 0) {
			_main_weapon = item_data["Equipped"];
			i++;
		}

		if (item_data.is_array() && item_data[1] == "weapon")
			_weapons.push_back(_data.getAddWeapon(item_data[0]));
	}
	this->tmp = true;
}

void	EquipSubmenu::getPlayerStats() {
	std::string	reply;
	json		json_reply;
	int			start;
	int			end;
	int			i = 0;

	reply = _link.inventory();
	if (reply == "")
		return;

	start = reply.find("[");
	end = reply.find("|");
	json_reply = json::parse(reply.substr(start, end - start));

	_weapons.clear();
	for (auto item_data : json_reply) {
		if (i == 0) {
			_main_weapon = item_data["Equipped"];
			i++;
		}

		if (item_data.is_array() && item_data[1] == "weapon")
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

	DrawTextEx(
		_assets.font,
		_main_weapon.c_str(),
		{_main_weapon_start_pos.x, _main_weapon_start_pos.y + y_offset},
		_text_scale,
		_spacing,
		WHITE
	);

	DrawTexturePro(
		_assets.sprites.at("HUD"),
		_big_sword_src,
		{_icon_main_weapon_start_pos.x, _icon_main_weapon_start_pos.y, _big_sword_src.width, _big_sword_src.height},
		{0, 0},
		0.0f,
		WHITE
	);

	for (size_t i = 0; i < _weapons.size(); i++) {
		id = _weapons.at(i)->getID();
		DrawTextEx(
			_assets.font,
			id.c_str(),
			{_weapons_start_pos.x, _weapons_start_pos.y + y_offset - _font_shift},
			_text_scale,
			_spacing,
			WHITE
		);

		DrawTexturePro(
			_assets.sprites.at("HUD"),
			_sword_src,
			{_icon_weapons_start_pos.x, _icon_weapons_start_pos.y + y_offset, _big_sword_src.width, _big_sword_src.height},
			{0, 0},
			0.0f,
			WHITE
		);

		y_offset += 30;
	}
}

void	EquipSubmenu::_drawStats() {
	float		y_offset = 10;

	for (size_t i = 0; i < _stats.size(); i++) {
		DrawTexturePro(
			_assets.sprites.at("HUD"),
			_stats_icons.at(i),
			{_icon_stats_start_pos.x, _icon_stats_start_pos.y + y_offset, _big_sword_src.width + 5, _big_sword_src.height + 5},
			{0, 0},
			0.0f,
			WHITE
		);

		DrawTextEx(
			_assets.font,
			_stats.at(i).c_str(),
			{_stats_start_pos.x, _stats_start_pos.y + y_offset - _font_shift},
			_text_scale,
			_spacing,
			WHITE
		);

		// DrawTextEx(
		// 	_assets.font,
		// 	_stats.at(i).c_str(),
		// 	{_stats_start_pos.x, _stats_start_pos.y + y_offset - _font_shift},
		// 	_text_scale,
		// 	_spacing,
		// 	WHITE
		// );

		y_offset += 30;
	}
}

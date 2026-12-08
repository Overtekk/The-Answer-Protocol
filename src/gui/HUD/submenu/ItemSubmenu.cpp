/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ItemSubmenu.cpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbuchy <nbuchy@student.42lehavre.fr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 10:49:50 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/08 10:19:56 by nbuchy           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "raylib.h"
# include "gui/HUD/submenu/ItemSubmenu.hpp"
# include "gui/HUD/submenu/SubmenuInterface.hpp"
# include "gui/connection/ServerLink.hpp"
# include "gui/data/VisualWorldState.hpp"
# include "config/LoadedAssets.hpp"
#include <cstddef>
# include <string>
# include <nlohmann/json.hpp>

using json = nlohmann::json;


ItemSubmenu::ItemSubmenu(
    VisualWorldState &data,
    ServerLink &link,
	LoadedAssets &assets,
	float scale
):
    SubmenuInterface(data, link, assets, scale)
{
    _background_src = {6, 1027, 521, 291};
    _background_dest = {GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f, 521 * _scale, 291 *_scale};

    Vector2   use_size = MeasureTextEx(_assets.font, "USE", _text_scale, _spacing);
    Vector2   toss_size = MeasureTextEx(_assets.font, "TOSS", _text_scale, _spacing);
    Vector2   key_size = MeasureTextEx(_assets.font, "KEY", _text_scale, _spacing);
    
    _text_offset = (_background_dest.width - (use_size.x + toss_size.x + key_size.x)) / 3;

    _item_text_start_pos.x = 10;
    _item_text_start_pos.y = use_size.y + 10;

    _updaters.push_back(&ItemSubmenu::_updateUse);
    _updaters.push_back(&ItemSubmenu::_updateToss);
    _updaters.push_back(&ItemSubmenu::_updateKey);

    _drawers.push_back(&ItemSubmenu::_drawUse);
    _drawers.push_back(&ItemSubmenu::_drawToss);
    _drawers.push_back(&ItemSubmenu::_drawKey);
}

void	ItemSubmenu::_updateIndex() {
    if (IsKeyReleased(KEY_A) == true or IsKeyReleased(KEY_LEFT)) {
        _index -= 1;
        if (_index < 0) { _index = 3 - 1; }
    }
    else if (IsKeyReleased(KEY_D) == true or IsKeyReleased(KEY_RIGHT)) {
        _index = (_index + 1) % 3;
    }
}

void	ItemSubmenu::getInventory() {
    std::string	reply;
	int			start;
	int			lenght;

	reply = _link.inventory();
	if (reply == "") { return; }

	start = reply.find("[") + 1;
	lenght = reply.find("|") - 1;

	_items.clear();
	_key_items.clear();
	for (auto item_data : json::parse(reply.substr(reply[start], lenght))) {
		if (item_data[1] == "consumable") {
			_items.push_back(_data.getAddConsumable(item_data[0]));
		}
		else if (item_data[1] == "key") {
			_key_items.push_back(_data.getAddKey(item_data[0]));
		}
	}
	this->tmp = true;
}

void    ItemSubmenu::updateSubmodul(){
    if (tmp == false) {
		getInventory();
	}

	this->_updateIndex();
	
	(this->*_updaters[_index])();
}

void	ItemSubmenu::_drawUse() {
    std::string id;
    float   y_offset = 10;
    for (size_t i = 0; i < _items.size(); i++) {
        id = _items.at(i)->getID();
        DrawTextEx(_assets.font,
            id.c_str(),
            {_item_text_start_pos.x, _item_text_start_pos.y + y_offset},
            _text_scale,
            _spacing,
            WHITE
        );
        y_offset += 10 + MeasureTextEx(_assets.font, id.c_str(), _text_scale, _spacing).y;
    }
}

void    ItemSubmenu::drawSubmenu() {
    float   start_x = (_background_dest.x - _background_dest.width / 2) + (_text_offset / 2) ;
    DrawTexturePro(
        _assets.sprites.at("HUD"),
        _background_src,
        _background_dest,
        {_background_dest.width / 2, _background_dest.height / 2},
        0.0f,
        WHITE
    );

    for (auto &text : {"USE", "TOSS", "KEY"}) {
        DrawTextEx(_assets.font,
            text,
            {start_x, (_background_dest.y - _background_dest.height / 2) + 25},
            _text_scale,
            _spacing,
            WHITE
        );
        start_x += _text_offset + MeasureTextEx(_assets.font, text, _text_scale, _spacing).x;
    }

	if (tmp == true) {
		(this->*_drawers[_index])();
	}
}

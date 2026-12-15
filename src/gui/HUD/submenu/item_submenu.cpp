/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   item_submenu.cpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbuchy <nbuchy@student.42lehavre.fr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 10:49:50 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/15 16:25:59 by nbuchy           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "gui/Items/VisualItem.hpp"
# include "gui/rooms/RoomManager.hpp"
# include "raylib.h"
# include "gui/HUD/TextBoxs/YesNoTextBox.hpp"
# include "gui/HUD/TextBoxs/AutoTextBox.hpp"
# include "gui/HUD/TextBoxs/TextBoxManager.hpp"
# include "gui/HUD/submenu/ItemSubmenu.hpp"
# include "gui/HUD/submenu/SubmenuInterface.hpp"
# include "gui/connection/ServerLink.hpp"
# include "gui/data/VisualWorldState.hpp"
# include "config/LoadedAssets.hpp"
# include <algorithm>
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
    _top_bg_x = _background_dest.x - _background_dest.width / 2;
    _top_bg_y = _background_dest.y - _background_dest.height / 2;
    

    Vector2   use_size = MeasureTextEx(_assets.font, "USE", _text_scale, _spacing);
    Vector2   toss_size = MeasureTextEx(_assets.font, "TOSS", _text_scale, _spacing);
    Vector2   key_size = MeasureTextEx(_assets.font, "KEY", _text_scale, _spacing);
	_actions_size.emplace("USE", use_size);
	_actions_size.emplace("TOSS", toss_size);
	_actions_size.emplace("KEY", key_size);
	_action_y = _top_bg_y + 25;
    _text_offset = (_background_dest.width - (use_size.x + toss_size.x + key_size.x)) / 3;

	_items_draw_box = Rectangle{
		_top_bg_x + (_background_dest.width -  (80 * _background_dest.width) / 100) / 2,
		// center the origine of the permiter betwen the actions text and the bottom of the bg
		_action_y + _font_height + ((_background_dest.height - 25 - _font_height) - ((_vertical_list_offset + _font_height) * _item_per_row)) / 2,
		(80 * _background_dest.width) / 100,
		// height = actions text + bg bottom
		((_vertical_list_offset + _font_height) * _item_per_row) - _vertical_list_offset
	};
	_avg_max_id_size = MeasureTextEx(assets.font, "W", _text_scale, _spacing).x * _max_char_lenght;
	_items_id_x_space = _avg_max_id_size + (_items_draw_box.width - _avg_max_id_size * 2);

    _updaters.push_back(&ItemSubmenu::_updateUse);
    _updaters.push_back(&ItemSubmenu::_updateToss);
    _updaters.push_back(&ItemSubmenu::_updateKey);

    _drawers.push_back(&ItemSubmenu::_drawUse);
    _drawers.push_back(&ItemSubmenu::_drawToss);
    _drawers.push_back(&ItemSubmenu::_drawKey);
}

// ============================== INDEX =======================================

void	ItemSubmenu::_updateIndex() {
    if (IsKeyReleased(KEY_A) == true or IsKeyReleased(KEY_LEFT)) {
        _index -= 1;
        if (_index < 0) { _index = _actions.size() - 1; }
    }
    else if (IsKeyReleased(KEY_D) == true or IsKeyReleased(KEY_RIGHT)) {
        _index = (_index + 1) % 3;
    }
}

int		ItemSubmenu::_updateItemIndex(size_t index, size_t vector_size) {
	// 2 row

	if ((IsKeyReleased(KEY_W) or IsKeyReleased(KEY_UP)) and index > 0) {
		return (index - 1);
	}
	else if ((IsKeyReleased(KEY_S) or IsKeyReleased(KEY_DOWN)) and index < (vector_size - 1)) {
		return (index + 1);
	}
	else if ((IsKeyReleased(KEY_D) or IsKeyReleased(KEY_RIGHT)) and (vector_size > _item_per_row and index < _item_per_row)) {
		return (std::clamp(int(index + _item_per_row), 0, int(vector_size - 1)));
	}
	else if ((IsKeyReleased(KEY_A) or IsKeyReleased(KEY_LEFT)) and index >= _item_per_row) {
		return (std::clamp(int(index - _item_per_row), 0, int(vector_size - 1)));
	}
	return (index);
}

void	ItemSubmenu::_resetItemsIndex() {
	_usable_items_index = 0;
	_toss_items_index = 0;
	_key_items_index = 0;
}

// ===================== INVENTORY UPDATES ====================================

void	ItemSubmenu::getInventory() {
    std::string	reply;
	int			start;
	int			lenght;

	reply = _link.inventory();
	if (reply == "") { return; }

	start = reply.find_first_of("[");
	lenght = (reply.find("|")) - start;

	_usable_items.clear();
	_toss_items.clear();
	_key_items.clear();
	for (auto item_data : json::parse(reply.substr(start, lenght))) {
		// if this is not a dict
        if (item_data.is_object() == false) {
            if (item_data[1] == "consumable") {
                _usable_items.push_back(_data.getAddConsumable(item_data[0]));
                _toss_items.push_back(_data.getAddConsumable(item_data[0]));
            }
			if (item_data[1] == "weapon") {
				_toss_items.push_back(_data.getAddConsumable(item_data[0]));
			}
            if (item_data[1] == "key") {
                _key_items.push_back(_data.getAddKey(item_data[0]));
            }
        }
	}
	_inventory_updated = true;
}

void	ItemSubmenu::_sendDrop() {
	if (_item_to_drop.empty() == true or _dropped == -1) { return; }

	if (_dropped == true) {
		if (_rooms->getCurrentRoom()->checkMapCollision({_user->getPos().x, _user->getPos().y, 1, 1})) {
			TextBoxManager::access().addTextBox<AutoTextBox>("Can't drop item here !");
		}
		else {
			_link.send_commande("DROP " + _item_to_drop, Commande::DROP);
		}
	}
	_dropped = -1;
	_item_to_drop = "";
}

void	ItemSubmenu::_reciveDrop() {
	std::string reply;
	std::string	id;
	VisualItem 	*item;

	reply = _link.getReply(Commande::DROP);
	if (reply.empty() or _link.isError(reply, Commande::DROP)) {
		return ;
	}
	_inventory_updated = false; // order on the next call to reset inventory
	_resetItemsIndex();

	id = reply.substr(reply.find("=") + 1);
	item = _data.searchItem(id); // Search if the unique item alredy exist, in normal gameplay, item already exist
	if (item == nullptr) {
		item = _data.getAddItem(id); // In case it don't already exist, we create an untyped item
	}
	_rooms->addItemToCurrentRoom(item, _user->getPos());
}

void	ItemSubmenu::_sendUse() {
	if (_item_to_use.empty() == true or _used == -1) { return; }

	if (_used == true) {
		_link.send_commande("USE ITEM " + _item_to_use, Commande::DROP);
	}
	_used = -1;
	_item_to_use = "";
}

void	ItemSubmenu::_reciveUse() {
	std::string reply;
	std::string	id;

	reply = _link.getReply(Commande::USE_ITEM);
	if (reply.empty() or _link.isError(reply, Commande::USE_ITEM)) {
		return ;
	}
	TextBoxManager::access().addTextBox<AutoTextBox>(reply.substr(reply.find(".") + 2), 1.0f);
	_inventory_updated = false; // order on the next call to reset inventory
	_resetItemsIndex();
}

// ======================= ACTIONS UPDATES ====================================

void	ItemSubmenu::_updateUse() {
	if (_usable_items.size() <= 0) { return; }
	_usable_items_index = _updateItemIndex(_usable_items_index, _usable_items.size());
	if (IsKeyReleased(KEY_ENTER) and _item_to_use.empty()) {
		_item_to_use = _usable_items.at(_usable_items_index)->getID();
		TextBoxManager::access().addTextBox<YesNoTextBox>("Use " + _item_to_use + " ?", _assets, &_used);
	}
}

void	ItemSubmenu::_updateToss() {
	if (_toss_items.size() <= 0) { return; }

	_toss_items_index = _updateItemIndex(_toss_items_index, _toss_items.size());
	if (IsKeyReleased(KEY_ENTER) and _item_to_drop.empty()) {
		_item_to_drop = _toss_items.at(_toss_items_index)->getID();
		TextBoxManager::access().addTextBox<YesNoTextBox>("Drop " + _item_to_drop + " ?", _assets, &_dropped);
	}
}

void	ItemSubmenu::_updateKey() {
	if (_key_items.size() <= 0) { return; }
	_key_items_index = _updateItemIndex(_key_items_index, _key_items.size());
}

// ========================== ACTIONS DRAW ====================================

void    ItemSubmenu::_displayItemID(std::vector<VisualItem *> &items, size_t index) {
    std::string id;
    float   	x_offset = 0;
    float   	y_offset = 0; // space betwen each item name

    for (size_t i = 0; i < items.size(); i++) {
        id = items.at(i)->getCopyID();
        // if the id is too long, cut it
		if (id.length() >= size_t(_max_char_lenght)) {
			id = id.substr(0, 12) + "...";
		}

        DrawTextEx(_assets.font,
            id.c_str(),
            {_items_draw_box.x + x_offset, _items_draw_box.y + y_offset - _font_shift},
            _text_scale,
            _spacing,
            WHITE
        );

		// Draw a heart on the current item if the action is selected and if there is no text box (_item_to_drop is empty when there is no YesNoTextBox)
		if (i == index and _selected == true and _item_to_drop.empty()) {
            DrawTexturePro(_assets.sprites.at("HUD"),
            _heart_src,
            {(_items_draw_box.x + x_offset) - _offset_heart_text, (_items_draw_box.y + y_offset), _heart_src.width, _heart_src.height},
			{0, 0},
            0,
            WHITE);
		}

        y_offset += _vertical_list_offset + _font_height;

		if (i % _item_per_row >= _item_per_row - 1) {
			y_offset = 0;
			x_offset += _items_id_x_space;
			if (x_offset >= _items_id_x_space * 2) { return; }
		}
    }
}

void	ItemSubmenu::_drawUse() {
	this->_displayItemID(_usable_items, _usable_items_index);
}

void	ItemSubmenu::_drawToss() {
	this->_displayItemID(_toss_items, _toss_items_index);
}

void	ItemSubmenu::_drawKey() {
	this->_displayItemID(_key_items, _key_items_index);
}

// ========================== MAIN SUBMENU ====================================

int    ItemSubmenu::updateSubmodul() {
    if (_inventory_updated == false) {
		getInventory();
	}

	if (_selected == true){
		// Update Sub-submenu
		if (IsKeyReleased(KEY_ESCAPE)) {
			_selected = false;
			_resetItemsIndex();
			_index = 0;
		}
		(this->*_updaters[_index])();
	}
	else {
		// Update submenu with the differents actions
		if (IsKeyReleased(KEY_ESCAPE)) {
			_inventory_updated = false;
			return (false);
		}
		this->_updateIndex();	
		if (IsKeyReleased(KEY_ENTER)) { _selected = true; }
	}

	_reciveDrop();
	_reciveUse();
	_sendDrop();
	_sendUse();
	return (true);
}

void    ItemSubmenu::drawSubmenu() {
    float		start_x = _top_bg_x + (_text_offset / 2);
    std::string action;
    Vector2  	action_size; 

	// Draw the box background
    DrawTexturePro(
        _assets.sprites.at("HUD"),
        _background_src,
        _background_dest,
        {_background_dest.width / 2, _background_dest.height / 2},
        0.0f,
        WHITE
    );

	// Draw each text action
    for (size_t i = 0; i < _actions.size(); i++) {
        action = _actions.at(i);
		action_size = _actions_size.at(action);

        DrawTextEx(_assets.font,
            action.c_str(),
            {start_x, _action_y - _font_shift},
            _text_scale,
            _spacing,
            WHITE
        );

		// draw a heart to indicat user that he is pointing this action
        if (_selected == false and i == size_t(_index)) { 
            DrawTexturePro(_assets.sprites.at("HUD"),
            _heart_src,
            {start_x - _offset_heart_text, _action_y, _heart_src.width, _heart_src.height},
			{0, 0},
            0,
            WHITE);
        }
        start_x += _text_offset + action_size.x;
    }

	if (_inventory_updated == true) {
		(this->*_drawers[_index])();
	}
}

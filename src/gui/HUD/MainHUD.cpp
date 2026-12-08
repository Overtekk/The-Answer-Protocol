/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   MainHUD.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: npillet <npillet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 11:37:33 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/07 12:08:47 by npillet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <cstddef>
# include <memory>
# include "raylib.h"
# include "gui/connection/ServerLink.hpp"
# include "gui/data/VisualWorldState.hpp"
# include "config/LoadedAssets.hpp"
# include "gui/HUD/MainHUD.hpp"
# include "gui/HUD/submenu/ItemSubmenu.hpp"
# include "gui/HUD/submenu/EquipSubmenu.hpp"

MainHUD::MainHUD(
    VisualWorldState &data,
    ServerLink &link,
	LoadedAssets &assets,
    float scale
):
    _data(data),
    _link(link),
    _assets(assets),
    _user(data.user.get()),
    _scale(scale)

{
    // _SUBMENU = {
    //     Submenu_struct{
    //         Rectangle{117, 22, 35, 18},
    //         std::make_unique<ItemSubmenu>(_data, _link, _assets),
    //         Rectangle{80, 19, 33, 24},
    //         Rectangle{43, 19, 33, 24},
    //         Rectangle{6, 19, 33, 24}
    //     },
    //     Submenu_struct{
    //         Rectangle{117, 47, 35, 18},
    //         std::make_unique<ItemSubmenu>(_data, _link, _assets),
    //         Rectangle{80, 44, 33, 24},
    //         Rectangle{43, 44, 33, 24},
    //         Rectangle{6, 44, 33, 24}
    //     },
    //     Submenu_struct{
    //         Rectangle{117, 72, 35, 18},
    //         std::make_unique<ItemSubmenu>(_data, _link, _assets),
    //         Rectangle{80, 69, 33, 24},
    //         Rectangle{43, 69, 33, 24},
    //         Rectangle{6, 69, 33, 24}
    //     },
    //     Submenu_struct{
    //         Rectangle{117, 97, 35, 18},
    //         std::make_unique<ItemSubmenu>(_data, _link, _assets),
    //         Rectangle{80, 94, 33, 24},
    //         Rectangle{43, 94, 33, 24},
    //         Rectangle{6, 94, 33, 24}
    //     }
    // };

    _SUBMENU.clear();

    _SUBMENU.emplace_back(Submenu_struct{
            Rectangle{117, 22, 35, 18},
            std::make_unique<ItemSubmenu>(_data, _link, _assets),
            Rectangle{80, 19, 33, 24},
            Rectangle{6, 19, 33, 24},
            Rectangle{43, 19, 33, 24}
        });
    _SUBMENU.emplace_back(Submenu_struct{
            Rectangle{117, 47, 35, 18},
            std::make_unique<EquipSubmenu>(_data, _link, _assets),
            Rectangle{80, 44, 33, 24},
            Rectangle{6, 44, 33, 24},
            Rectangle{43, 44, 33, 24}
        });
    _SUBMENU.emplace_back(Submenu_struct{
            Rectangle{117, 72, 35, 18},
            std::make_unique<ItemSubmenu>(_data, _link, _assets),
            Rectangle{80, 69, 33, 24},
            Rectangle{6, 69, 33, 24},
            Rectangle{43, 69, 33, 24}
        });
    _SUBMENU.emplace_back(Submenu_struct{
            Rectangle{117, 97, 35, 18},
            std::make_unique<ItemSubmenu>(_data, _link, _assets),
            Rectangle{80, 94, 33, 24},
            Rectangle{6, 94, 33, 24},
            Rectangle{43, 94, 33, 24}
        });

    _dest_text = {
        10.0f,
        (_background.height - (18.0f * _scale)) / 2.0f,
        35.0f * _scale,
        18.0f * _scale
    };
    _dest_icon = {
        0,
        (_background.height - (24.0f * _scale)) / 2.0f,
        33.0f * _scale,
        24.0f * _scale,
    };

    _icons_width = _background.width - ((_dest_text.width + _text_offset) * 2);
    _icons_offset = (_icons_width - (_dest_icon.width * _SUBMENU.size())) / _SUBMENU.size();
}

bool	MainHUD::isEnable() const {
    return (_enable);
}

void	MainHUD::_updateIndex() {
    if (IsKeyReleased(KEY_A) == true or IsKeyReleased(KEY_LEFT)) {
        _index -= 1;
        if (_index < 0) { _index = _SUBMENU.size() - 1; }
    }
    else if (IsKeyReleased(KEY_D) == true or IsKeyReleased(KEY_RIGHT)) {
        _index = (_index + 1) % _SUBMENU.size();
    }
}

void	MainHUD::update() {
    if (IsKeyReleased(_ENABLE_KEY) == true and _selected == false) {
        _enable = not _enable;
        if (_enable == false) { _index = 0; } // reset the index when menu is closed
    }

    if (_enable == true) {
        if (IsKeyReleased(KEY_ENTER) == true) { _selected = true; }
        else if (IsKeyReleased(_ENABLE_KEY) == true) { _selected = false; }

        // if selected is true, update the submenu insted of the top menu
        if (_selected == true) {
            _SUBMENU[_index].submenu->updateSubmodul();
        }
        else {
            _updateIndex();
        }
    }
}

void    MainHUD::_drawSubmenuList() {
    Rectangle   *icon_src;
    DrawRectangleRec(_background, BLACK);

    Rectangle   tmp{
        800 - (10 + (35.0f * _scale)),
        (_background.height - (18.0f * _scale)) / 2.0f,
        35.0f * _scale,
        18.0f * _scale
    };

    DrawTexturePro(_assets.sprites.at("HUD"), _SUBMENU.at(_index).src_text, _dest_text, {0.0f, 0.0f}, 0.0f, WHITE);
    DrawTexturePro(_assets.sprites.at("HUD"), {117.0f, 22.0f, 35.0f, 18.0f}, tmp, {0.0f, 0.0f}, 0.0f, WHITE);

    _dest_icon.x = (_icons_offset / 2) + _dest_text.width + 10;

    for (size_t i = 0; i < _SUBMENU.size(); i++) {
        if (i == size_t(_index)) {
            if (_selected == true) { icon_src = &_SUBMENU[i]._selected_icon; }
            else { icon_src = &_SUBMENU[i]._highlight_icon; }
        }
        else { icon_src = &_SUBMENU[i]._icon; }

        DrawTexturePro(_assets.sprites.at("HUD") , *icon_src, _dest_icon, {0.0f, 0.0f}, 0.0f, WHITE);
        _dest_icon.x += _icons_offset + _dest_icon.width;
    }
}


void	MainHUD::drawMainHUD() {
    if (_enable == true) {
        _drawSubmenuList();

        if (_selected == true) {
            _SUBMENU[_index].submenu->drawSubmenu();
        }
    }
}

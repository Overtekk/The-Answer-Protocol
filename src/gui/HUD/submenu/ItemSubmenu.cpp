/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ItemSubmenu.cpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: npillet <npillet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 10:49:50 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/10 10:42:17 by npillet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "raylib.h"
# include "gui/HUD/submenu/ItemSubmenu.hpp"
# include "gui/HUD/submenu/SubmenuInterface.hpp"
# include "gui/connection/ServerLink.hpp"
# include "gui/data/VisualWorldState.hpp"
# include "config/LoadedAssets.hpp"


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

    _use_size = MeasureTextEx(_assets.font, "USE", _text_scale, 0.0);
    _toss_size = MeasureTextEx(_assets.font, "TOSS", _text_scale, 0.0);
    _key_size = MeasureTextEx(_assets.font, "KEY", _text_scale, 0.0);

    _text_offset = (_use_size.x + _toss_size.x + _key_size.x + _spacing * 3) / 3;
}

int    ItemSubmenu::updateSubmodul(){
    return (false);
}

void    ItemSubmenu::drawSubmenu() {
    DrawTexturePro(
        _assets.sprites.at("HUD"),
        _background_src,
        _background_dest,
        {_background_dest.width / 2, _background_dest.height / 2},
        0.0f,
        WHITE
    );

    DrawTextEx(_assets.font,
        "USE",
        {(_background_dest.x + (_text_offset / 2)) - _background_dest.width / 2, _background_dest.y - _background_dest.height / 2},
        //{0, 0},
        40,
        _spacing,
        WHITE
    );
}
